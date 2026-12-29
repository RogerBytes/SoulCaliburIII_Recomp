import importlib.util
import io
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location('sc3_decomp', ROOT / 'scripts/sc3_decomp.py')
lift = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(lift)
LIBS = importlib.util.spec_from_file_location('sc3_decomp_libraries', ROOT / 'scripts/sc3_decomp_libraries.py')
libraries = importlib.util.module_from_spec(LIBS)
LIBS.loader.exec_module(libraries)
VERIFY = importlib.util.spec_from_file_location('verify_decomp', ROOT / 'tests/verify_decomp.py')
verify = importlib.util.module_from_spec(VERIFY)
VERIFY.loader.exec_module(verify)


def body(statements='', delay=''):
    return """
    ctx->pc = entry ? entry : 0x100008u;
    if (BOZO_UNLIKELY(entry != 0))
    {
        switch (entry)
        {
        case 0x100008u: break;
        default: bozo_resume_failed(rdram, ctx, rt, entry); return;
        }
    }
""" + statements + '    { const uint32_t target = BZ_W(31); ' + delay + 'ctx->pc = target; return; }\n'


READ = 'BZ_D(2) = bozo::sx32(bozo::load<uint32_t>(rdram, ctx, rt, (BZ_W(4) + 0x20u)));'
WRITE = 'bozo::store<uint32_t>(rdram, ctx, rt, BZ_W(4), BZ_W(2));'


def conditional_body(prefix='', delay='', likely='', fallthrough='', suffix='', ret=''):
    branch = ('{ const bool c = BZ_D(4) == BZ_D(0); ' + delay +
              ' if (c) { ' + likely + 'goto L_100020; } }')
    lines = [prefix, branch, fallthrough, 'L_100020:;', suffix]
    source = body('\n'.join(filter(None, lines)) + '\n', ret)
    return source.replace('        case 0x100008u:',
                          '        case 0x100020u: goto L_100020;\n        case 0x100008u:')


def diamond_body(left, right, suffix, likely=''):
    source = conditional_body(likely=likely, fallthrough=left + ' goto L_100030;',
                              suffix=right + '\nL_100030:;\n' + suffix)
    return source.replace('        case 0x100008u:',
                          '        case 0x100030u: goto L_100030;\n        case 0x100008u:')


def call_body(setup=READ, finish=WRITE, delay='BZ_D(4) = BZ_D(2);', ret=''):
    call = (f'BZ_D(31) = 0x100020ull; {delay} if (bozo::checkpoint(rdram, ctx, rt, 8, 0x200008u)) return; '
            'func_0x200008(rdram, ctx, rt); if (BOZO_UNLIKELY(ctx->pc != 0x100020u || ctx->leaving)) return;')
    lines = [setup, call, 'L_100020:;', finish]
    source = body('\n'.join(lines) + '\n', ret)
    return source.replace('        case 0x100008u:',
                          '        case 0x100020u: goto L_100020;\n        case 0x100008u:')


def chain_body():
    second = ('BZ_D(31) = 0x100030ull; BZ_D(4) = BZ_D(31); '
              'if (bozo::checkpoint(rdram, ctx, rt, 5, 0x200008u)) return; '
              'func_0x200008(rdram, ctx, rt); if (BOZO_UNLIKELY(ctx->pc != 0x100030u || ctx->leaving)) return;')
    source = call_body(finish='\n'.join([WRITE, second, 'L_100030:;', READ]))
    return source.replace('        case 0x100008u:',
                          '        case 0x100030u: goto L_100030;\n        case 0x100008u:')


def indirect_second_call(source):
    source = source.replace('BZ_D(31) = 0x100030ull;',
                                  '{ const uint32_t target = BZ_W(4); BZ_D(31) = 0x100030ull;')
    source = source.replace('5, 0x200008u)) return; func_0x200008(rdram, ctx, rt);',
                            '5, target)) return; bozo_call_indirect(rdram, ctx, rt, target);')
    source = source.replace('|| ctx->leaving)) return;\nL_100030:;', '|| ctx->leaving)) return; }\nL_100030:;')
    return source


class LiftTests(unittest.TestCase):
    def test_skip_one_call_preserves_pc_and_adjusts_next_link_before_delay(self):
        guard = '{ const bool c = BZ_D(4) == BZ_D(0);  if (c) { goto L_100020; } }'
        source = chain_body().replace(READ, guard, 1)
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call-rejoin')
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertIn('bindings.skippedBytes = 0x18u; goto L_100020;', driver)
        self.assertIn('case 0x100020u: goto L_100020;', driver)
        self.assertEqual(driver.count('bozo::checkpoint('), 2)
        self.assertEqual(driver.count('bindings.skippedBytes ='), 1)
        join = text.split('static void continuation_0x100008(', 1)[1].split('\n}', 1)[0]
        self.assertIn('memory.linkBase(cpu) + 0x10u;', join)
        self.assertIn('const uint64_t value2 = value1;', join)
        self.assertNotIn('cpu.pc =', join)
        self.assertEqual(lift.lift('100008', source.replace('goto L_100020; }', 'goto L_100024; }')),
                         ('checkpoint', None))

    def test_multiple_checkpoints_can_branch_to_one_cleanup(self):
        guard = '{ const bool c = BZ_D(2) == BZ_D(0);  if (c) { goto L_100030; } }'
        source = chain_body().replace(READ, guard, 1).replace(WRITE, guard)
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call-guard')
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertEqual(driver.count('runGuarded('), 2)
        self.assertEqual(driver.count('goto L_100030;'), 3)
        self.assertEqual(driver.count('L_100030:;'), 1)
        self.assertLess(driver.index('runGuarded('), driver.index('bozo::checkpoint('))
        self.assertLess(driver.index('bozo::checkpoint('), driver.rindex('runGuarded('))
        self.assertLess(driver.rindex('runGuarded('), driver.rindex('bozo::checkpoint('))
        self.assertEqual(driver.count('continuation_0x100008_2'), 1)
        self.assertEqual(lift.lift('100008', source.replace('goto L_100030; }', 'goto L_100020; }', 1)),
                         ('checkpoint', None))

    def test_middle_guard_does_not_skip_the_first_dispatch(self):
        guard = '{ const bool c = BZ_D(2) == BZ_D(0);  if (c) { goto L_100030; } }'
        source = chain_body().replace(WRITE, guard)
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call-guard')
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertLess(driver.index('bozo::checkpoint('), driver.index('runGuarded('))
        self.assertLess(driver.index('runGuarded('), driver.rindex('bozo::checkpoint('))
        self.assertEqual(driver.count('runGuarded('), 1)
        self.assertIn('goto L_100030;', driver.split('runGuarded(', 1)[1])
        self.assertIn('static uint64_t finish_0x100008(', text)
        self.assertIn('static void original_0x100008(', text)
        self.assertEqual(lift.lift('100008', source.replace('goto L_100030; }', 'goto L_100020; }')),
                         ('checkpoint', None))

    def test_guard_can_join_the_final_resume_without_extra_cleanup(self):
        guard = '{ const bool c = BZ_D(4) == BZ_D(0);  if (c) { goto L_100030; } }'
        source = chain_body().replace(READ, guard, 1)
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call-guard')
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertIn('goto L_100030;', driver.split('runGuarded(', 1)[1])
        self.assertEqual(driver.count('L_100030:;'), 1)
        self.assertEqual(driver.count('continuation_0x100008_2'), 1)
        self.assertNotIn('continuation_0x100008_3', driver)
        self.assertEqual(driver.count('bozo::checkpoint('), 2)

    def test_only_known_inert_pipeline_markers_elide(self):
        baseline = lift.lift('100008', body(READ + '\n' + WRITE + '\n'))
        for marker in ('/* vnop */', '/* vwaitq: Q is ready at once */', '/* no caches, no pipeline to drain */'):
            source = body('\n'.join([READ, marker, WRITE, '']))
            self.assertEqual(lift.lift('100008', source), baseline)
            self.assertEqual(lift.lift('100008', source.replace(marker, marker + ' unknown();'))[0], 'unsupported')
        self.assertEqual(lift.lift('100008', body('/* other */\n' + READ + '\n'))[0], 'unsupported')

    def test_dead_address_calculations_leave_the_bound_load_and_register_writes(self):
        steps = ['BZ_D(4) = 0x470000ull;',
                 'BZ_D(4) = bozo::sx32(BZ_W(4) + 0xffffe608u);',
                 READ.replace('(BZ_W(4) + 0x20u)', 'BZ_W(4)'),
                 'BZ_D(4) = BZ_D(5);']
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('memory.read<uint32_t>(sc3::decomp::globals::frameNumber)', text)
        self.assertNotIn('0x470000', text)
        self.assertNotIn('0xffffe608', text)
        self.assertIn('cpu.r[4].ud[0] = value3;', text)
        _, live = lift.lift('100008', body('\n'.join(steps[:-1]) + '\n'))
        self.assertNotIn('0x470000ull', live)
        self.assertIn('globals::frameNumber.writeAddress(cpu, 4);', live)

    def test_live_high_half_uses_the_bound_field_and_preserves_wide_sources(self):
        source = body('BZ_D(4) = 0x470000ull;\n' + READ.replace('0x20u', '0xffffe608u') + '\n')
        _, text = lift.lift('100008', source)
        self.assertIn('globals::frameNumber.writeBase(cpu, 4);', text)
        self.assertNotIn('0x470000ull', text)
        _, wide = lift.lift('100008', source.replace('0x470000ull', '0x100470000ull'))
        self.assertIn('globals::frameNumber)', wide)
        self.assertIn('0x100470000ull', wide)
        self.assertNotIn('writeBase(', wide)

    def test_split_arguments_use_field_offsets_without_rewriting_device_values(self):
        for high, operation, field in (
                ('0x470000', 'bozo::sx32(BZ_W(4) + 0xffffe608u)', 'FrameField<0x48u>'),
                ('0x470000', 'bozo::sx32(BZ_W(4) + 0xfe0u)', 'HeapField<0x0u>'),
                ('0x70000000', 'BZ_D(4) | 0x24ull', 'Scratchpad<0x24u>')):
            setup = f'BZ_D(4) = {high}ull;\nBZ_D(4) = {operation};\n'
            _, text = lift.lift('100008', body(setup))
            self.assertIn(field + '{}.writeAddress(cpu, 4);', text)
            self.assertNotIn(high + 'ull', text)
        for base in ('0x12000000', '0x170000000'):
            _, text = lift.lift('100008', body(f'BZ_D(4) = {base}ull;\nBZ_D(4) = BZ_D(4) | 0x24ull;\n'))
            self.assertIn(base + 'ull', text)
            self.assertNotIn('writeAddress', text)

    def test_copied_field_pointer_stores_keep_the_original_binding(self):
        steps = ['BZ_D(2) = 0x580000ull;', 'BZ_D(2) = bozo::sx32(BZ_W(2) + 0xffffb740u);',
                 'BZ_D(3) = BZ_D(2) + BZ_D(0);', 'BZ_D(2) = BZ_D(7);',
                 WRITE.replace('BZ_W(2)', 'BZ_W(3)'), WRITE]
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('memory.writeAddress(object0, 0x0u, sc3::decomp::DataField<0x114640u>{});', text)
        self.assertNotIn('0x580000ull', text)
        self.assertIn('memory.write<uint32_t>(object0, 0x0u, uint32_t(value3));', text)
        self.assertIn('writeAddress(cpu, 3);', text)

    def test_pointer_stores_respect_destination_width_and_pending_store_limit(self):
        setup = 'BZ_D(2) = 0x70000000ull;\nBZ_D(2) = BZ_D(2) | 0x24ull;\nBZ_D(4) = 0x470ff0ull;\n'
        _, text = lift.lift('100008', body(setup + WRITE + '\n'))
        self.assertIn('memory.writeAddress(sc3::decomp::globals::heapCapacity, sc3::decomp::Scratchpad<0x24u>{});', text)
        wide = WRITE.replace('uint32_t', 'uint64_t').replace('BZ_W(2)', 'BZ_D(2)')
        _, text = lift.lift('100008', body(setup + wide + '\n'))
        self.assertIn('memory.write<uint64_t>', text)
        self.assertNotIn('memory.writeAddress(', text)
        self.assertEqual(lift.lift('100008', body(setup + (WRITE + '\n') * 129))[0], 'unsupported')

    def test_overwritten_loads_keep_faults_and_store_operands(self):
        steps = [READ, 'BZ_D(2) = 0x470000ull;', WRITE, 'BZ_D(2) = BZ_D(5);']
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('memory.read<uint32_t>', text)
        self.assertIn('value1 = 0x470000ull;', text)
        self.assertIn('memory.write<uint32_t>', text)

    def test_loop_guard_can_bypass_all_iterations_and_resume_at_cleanup(self):
        guard = '{ const bool c = BZ_D(4) == BZ_D(0);  if (c) { goto L_100030; } }'
        branch = ('{ const bool c = BZ_D(2) != BZ_D(0); if (c) { BZ_D(2) = BZ_D(3); '
                  'if (bozo::checkpoint(rdram, ctx, rt, 32, 0x100020u)) return; goto L_100020; } }')
        source = body('\n'.join([guard, READ, 'L_100020:;', branch, 'L_100030:;', WRITE, '']))
        source = source.replace('        case 0x100008u:',
                                '        case 0x100020u: goto L_100020;\n        case 0x100030u: goto L_100030;\n'
                                '        case 0x100008u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'loop')
        self.assertLess(text.index('if (repeat)'), text.index('cpu.r[3]'))
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertIn('if (sc3::decomp::runGuarded(', driver)
        self.assertLess(driver.index('bozo::checkpoint('), driver.index('L_100030:;'))
        self.assertLess(driver.index('L_100030:;'), driver.index('continuation_0x100008'))
        _, steps = verify.loop_case(text, source, '100008')
        self.assertIn('0x100020, 32, 0x100030', steps)
        bad = source.replace('L_100030:;', WRITE + '\nL_100030:;')
        self.assertEqual(lift.lift('100008', bad), ('checkpoint', None))

    def test_loop_resume_inside_forward_branch_runs_a_partial_iteration_once(self):
        guard = '{ const bool c = BZ_D(2) == BZ_D(0);  if (c) { goto L_100030; } }'
        branch = ('{ const bool c = BZ_D(2) != BZ_D(0); ' + WRITE + ' if (c) { '
                  'if (bozo::checkpoint(rdram, ctx, rt, 32, 0x100020u)) return; goto L_100020; } }')
        source = body('\n'.join([READ, 'L_100020:;', guard, WRITE, 'L_100030:;', branch, '']))
        source = source.replace('        case 0x100008u:',
                                '        case 0x100020u: goto L_100020;\n        case 0x100030u: goto L_100030;\n'
                                '        case 0x100008u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'loop')
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertIn('case 0x100030u: goto step_entry;', driver)
        self.assertIn('case 0x100030u: goto L_100030;', text)
        self.assertIn('rt, entry, originalStep_', driver)
        self.assertLess(driver.index('while ('), driver.rindex('entry = 0;'))
        self.assertLess(driver.rindex('entry = 0;'), driver.index('bozo::checkpoint('))
        _, steps = verify.loop_case(text, source, '100008')
        self.assertIn('0x100020, 32, 0}', steps)
        overflow = source.replace(WRITE, '\n'.join([WRITE] * 128), 1)
        self.assertEqual(lift.lift('100008', overflow), ('checkpoint', None))

    def test_loop_iteration_samples_before_delay_and_checks_only_on_repeat(self):
        branch = ('{ const bool c = BZ_D(2) != BZ_D(0); BZ_D(2) = BZ_D(3); if (c) { '
                  'if (bozo::checkpoint(rdram, ctx, rt, 32, 0x100020u)) return; goto L_100020; } }')
        source = body('\n'.join([READ, 'L_100020:;', WRITE, branch, '']))
        source = source.replace('        case 0x100008u:',
                                '        case 0x100020u: goto L_100020;\n        case 0x100008u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'loop')
        self.assertLess(text.index('const bool repeat'), text.index('cpu.r[3]'))
        self.assertIn('memory.transfer = repeat;', text)
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertLess(driver.index('leaf_0x100008'), driver.index('L_100020:;'))
        self.assertLess(driver.index('while ('), driver.index('bozo::checkpoint('))
        self.assertLess(driver.index('bozo::checkpoint('), driver.index('continuation_0x100008'))
        self.assertEqual(driver.count('bozo::checkpoint('), 1)
        _, steps = verify.loop_case(text, source, '100008')
        self.assertIn('0x100020, 32', steps)
        with self.assertRaises(ValueError):
            verify.loop_case(text.replace('rt, 32,', 'rt, 64,'), source, '100008')
        for bad in (source.replace('rt, 32,', 'rt, 0,'), source.replace('32, 0x100020u', '32, 0x100024u'),
                    source.replace('goto L_100020; }', 'goto L_100030; }')):
            self.assertEqual(lift.lift('100008', bad), ('checkpoint', None))

    def test_setup_join_preserves_internal_entry_before_the_call(self):
        guard = '{ const bool c = BZ_D(4) == BZ_D(0);  if (c) { goto L_100018; } }'
        setup = '\n'.join([guard, WRITE, 'L_100018:;'])
        source = call_body(setup=setup, delay='BZ_D(4) = BZ_D(31);').replace(
            '        case 0x100020u:', '        case 0x100018u: goto L_100018;\n        case 0x100020u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call')
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertIn('case 0x100018u: original_0x100008(rdram, ctx, rt, entry); goto checkpoint_0;', driver)
        self.assertLess(driver.index('sc3::decomp::run('), driver.index('checkpoint_0:;'))
        self.assertLess(driver.index('checkpoint_0:;'), driver.index('bozo::checkpoint('))
        self.assertLess(text.index('memory.write'), text.index('cpu.pc + 0x18u;'))
        self.assertEqual(text.count('bozo::checkpoint('), 1)
        for bad in (source.replace('goto L_100018; }', 'goto L_100020; }'),
                    source.replace(WRITE + '\nL_', WRITE + '\n{ const uint32_t target = BZ_W(31); '
                                   'ctx->pc = target; return; }\nL_'),
                    source.replace(WRITE + '\nL_', (WRITE + '\n') * 128 + 'L_').replace('BZ_D(4) = BZ_D(31);', WRITE)):
            self.assertEqual(lift.lift('100008', bad), ('checkpoint', None))

    def test_branch_between_checkpoints_skips_only_local_setup(self):
        guard = '{ const bool c = BZ_D(2) == BZ_D(0);  if (c) { goto L_100028; } }'
        source = chain_body().replace(WRITE, '\n'.join([guard, WRITE, 'L_100028:;'])).replace(
            '        case 0x100030u:', '        case 0x100028u: goto L_100028;\n        case 0x100030u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call')
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertIn('case 0x100028u: finish_0x100008(rdram, ctx, rt, entry); goto checkpoint_1;', driver)
        self.assertEqual(driver.count('bozo::checkpoint('), 2)
        self.assertLess(driver.index('L_100020:;'), driver.index('checkpoint_1:;'))
        self.assertLess(driver.index('checkpoint_1:;'), driver.index('L_100030:;'))
        self.assertIn('cpu.pc + 0x10u;', text)

    def test_guard_can_skip_checkpoint_chain_without_skipping_cleanup(self):
        guard = ('{ const bool c = BZ_D(4) == BZ_D(0); ' + WRITE + ' if (c) { goto L_100040; } }')
        finish = READ + '\nL_100040:;\nBZ_D(31) = bozo::load<uint64_t>(rdram, ctx, rt, BZ_W(29));'
        source = call_body(setup=guard, finish=finish).replace(
            '        case 0x100008u:', '        case 0x100040u: goto L_100040;\n        case 0x100008u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call-guard')
        self.assertLess(text.index('const bool skip'), text.index('memory.write'))
        self.assertLess(text.index('memory.write'), text.index('if (skip)'))
        self.assertLess(text.index('memory.transfer = sc3::decomp::skipCall;'), text.index('cpu.pc + 0x18u;'))
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertLess(driver.index('runGuarded'), driver.index('bozo::checkpoint'))
        self.assertLess(driver.index('L_100020:;'), driver.index('L_100040:;'))
        self.assertLess(driver.index('L_100040:;'), driver.index('continuation_0x100008_2'))
        self.assertEqual(driver.count('func_0x200008('), 1)

    def test_guard_likely_delay_only_runs_on_bypass(self):
        guard = ('{ const bool c = BZ_D(4) == BZ_D(0); if (c) { ' + WRITE + ' goto L_100040; } }')
        source = call_body(setup=guard, finish=READ + '\nL_100040:;\n' + WRITE).replace(
            '        case 0x100008u:', '        case 0x100040u: goto L_100040;\n        case 0x100008u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call-guard')
        self.assertLess(text.index('if (skip)'), text.index('memory.write'))
        self.assertLess(text.index('memory.write'), text.index('memory.transfer'))
        reflexive = 'bozo::fcompare(ctx, bozo::ps2f::eq(BZ_F(1), BZ_F(1)));\n'
        for invalid in (source.replace(guard, reflexive + guard.replace('BZ_D(4) == BZ_D(0)', 'bozo::fcond(ctx)')),
                        source.replace('goto L_100040; }', 'goto L_100020; }'),
                        source.replace('L_100040:;', 'L_100048:;'),
                        source.replace(guard, guard + '\n' + guard)):
            self.assertEqual(lift.lift('100008', invalid), ('checkpoint', None))

    def test_forward_jump_executes_delay_on_left_and_merges_constant_bindings(self):
        for alternate, shared in (('0x46e608', True), ('0x46e60c', False)):
            source = diamond_body('BZ_D(4) = 0x46e608ull;', f'BZ_D(4) = {alternate}ull;', WRITE)
            kind, text = lift.lift('100008', source)
            self.assertEqual(kind, 'conditional')
            self.assertIn('if (!taken)', text)
            self.assertLess(text.index('0x46e608ull'), text.index('else'))
            self.assertNotIn('goto', text)
            self.assertEqual('globals::frameNumber' in text, shared)
            self.assertEqual('memory.record(' in text, not shared)
            self.assertEqual(text.count('memory.write'), 1)

    def test_likely_delay_precedes_only_the_taken_arm(self):
        source = diamond_body(READ, WRITE, 'BZ_D(2) = BZ_D(0);', likely='BZ_D(4) = 0x46e608ull; ')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'conditional')
        self.assertLess(text.index('memory.read'), text.index('else'))
        self.assertLess(text.index('else'), text.index('0x46e608ull'))
        self.assertLess(text.index('0x46e608ull'), text.index('globals::frameNumber'))

    def test_diamond_store_limit_includes_shared_suffix_and_longer_arm(self):
        source = diamond_body('\n'.join([WRITE] * 127), WRITE, WRITE)
        self.assertEqual(lift.lift('100008', source)[0], 'conditional')
        self.assertIsNone(lift.lift('100008', source.replace('L_100030:;', 'L_100030:;\n' + WRITE))[1])
        self.assertIsNone(lift.lift('100008', source.replace('goto L_100030;\nL_', 'goto L_100020;\nL_'))[1])

    def test_indexed_data_uses_static_owner_and_original_index_value(self):
        steps = ['BZ_D(2) = 0x470000ull;', 'BZ_D(5) = BZ_D(6);',
                 'BZ_D(4) = bozo::sx32(BZ_W(5) + BZ_W(2));',
                 'BZ_D(4) = bozo::sx32(BZ_W(4) + 0xffffe608u);',
                 'BZ_D(5) = BZ_D(7);', WRITE, READ.replace('0x20u', '0x4u')]
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('memory.indexed<0x8u>(sc3::decomp::FrameField<0x48u>{}, uint32_t(value1))', text)
        self.assertNotIn('memory.view(', text)
        self.assertIn('memory.read<uint32_t>(object0, 0x4u)', text)

    def test_indexed_scratchpad_and_unrelated_dynamic_pointer_do_not_share_views(self):
        steps = ['BZ_D(3) = 0x70000000ull;', 'BZ_D(4) = bozo::sx32(BZ_W(3) + BZ_W(6));',
                 READ, 'BZ_D(4) = BZ_D(6);', WRITE]
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('memory.indexed<0x4u>(sc3::decomp::Scratchpad<0x20u>{}, uint32_t(cpu.r[6].ud[0]))', text)
        self.assertIn('object1 = memory.record(cpu, 6, 0, 0x4u)', text)

    def test_aligned_indexed_transfers_use_the_complete_effective_address(self):
        steps = ['BZ_D(3) = 0x470000ull;', 'BZ_D(4) = bozo::sx32(BZ_W(3) + BZ_W(6));',
                 'bozo::load128(rdram, ctx, rt, BZ_W(4), &BZ_Q(5));']
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('memory.aligned<16>(uint32_t(value1), 0u, 0, 0x10u)', text)
        self.assertNotIn('memory.indexed', text)

    def test_conditional_transfer_after_call_preserves_the_resume_pc(self):
        guard = ('{ const bool c = BZ_D(2) == BZ_D(0);  if (c) { goto L_100040; } }\n'
                 'BZ_D(31) = BZ_D(6); func_0x300008(rdram, ctx, rt); return;\n'
                 'L_100040:;\nBZ_D(31) = BZ_D(7);')
        source = call_body(finish=guard).replace('        case 0x100008u:',
                                               '        case 0x100040u: goto L_100040;\n        case 0x100008u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call-dispatch')
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertIn('case 0x100040u: goto dispatch;', driver)
        self.assertIn('L_100020:;\n    entry = 0;\ndispatch:;', driver)
        self.assertIn('sc3::decomp::Exit::Dispatch, &bindings', driver)
        self.assertEqual(text.count('func_0x300008(rdram, ctx, rt);'), 1)
        self.assertIn('return 0u;', text)
        checked, _ = verify.call_case(text, source, '100008', routes=True)
        self.assertEqual(checked.count('tailCalls = 1;'), 2)
        with self.assertRaises(ValueError):
            verify.call_case(text.replace('func_0x300008', 'func_0x300010'), source, '100008', routes=True)

    def test_two_destinations_after_a_checkpoint_can_share_the_callee(self):
        guard = ('{ const bool c = BZ_D(2) == BZ_D(0);  if (c) { goto L_100040; } }\n'
                 'func_0x200008(rdram, ctx, rt); return;\nL_100040:;\n' + WRITE)
        source = call_body(finish=guard).replace('        case 0x100008u:',
                                               '        case 0x100040u: goto L_100040;\n        case 0x100008u:')
        source = source[:source.rindex('{ const uint32_t target')] + (
            'bozo_tail_call(rdram, ctx, rt, 0x300008u); return;\nfunc_0x400008(rdram, ctx, rt);\n')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call-dispatch')
        checked, _ = verify.call_case(text, source, '100008', routes=True)
        self.assertEqual(checked.count('simulateCall(ctx);'), 2)
        self.assertEqual(checked.count('tailCalls = 1;'), 2)
        self.assertEqual(checked.count('tailCalls = 2;'), 2)
        self.assertNotIn('func_0x400008', checked)
        broken = source.replace('goto L_100040; }', 'goto L_100020; }')
        self.assertEqual(lift.lift('100008', broken), ('checkpoint', None))

    def test_return_block_branch_preserves_internal_resume_entry(self):
        guard = ('{ const bool c = BZ_D(2) == BZ_D(0); if (c) { ' + WRITE + ' goto L_100040; } }\n' +
                 READ + '\nL_100040:;\nBZ_D(31) = bozo::load<uint64_t>(rdram, ctx, rt, BZ_W(29));')
        source = call_body(finish=guard).replace('        case 0x100008u:',
                                               '        case 0x100040u: goto L_100040;\n        case 0x100008u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call')
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertIn('case 0x100040u: return finish_0x100008(rdram, ctx, rt, entry);', driver)
        self.assertNotIn('goto L_100040;', driver)
        self.assertIn('case 0x100020u: goto L_100020;', driver)
        self.assertIn('case 0x100040u: goto L_100040;', text)
        self.assertIn('const bool taken = cpu.r[2].ud[0] == 0ull;', text)
        self.assertIn('cpu.r[31].ud[0] = value0;', text)
        self.assertEqual(text.count('bozo::checkpoint('), 1)

    def test_final_branch_cannot_jump_back_into_setup_or_clobber_the_return_slot(self):
        guard = '{ const bool c = BZ_D(2) == BZ_D(0);  if (c) { goto L_100040; } }\n' + WRITE + '\nL_100040:;'
        source = call_body(finish=guard).replace('        case 0x100008u:',
                                               '        case 0x100040u: goto L_100040;\n        case 0x100008u:')
        for bad in (source.replace('goto L_100040; }', 'goto L_100020; }'),
                    source.replace('ctx->pc = target;', 'BZ_D(31) = BZ_D(2); ctx->pc = target;'),
                    source.replace('L_100040:;', 'L_100048:;')):
            self.assertEqual(lift.lift('100008', bad), ('checkpoint', None))

    def test_terminal_branches_dispatch_without_a_local_return(self):
        source = conditional_body(fallthrough='func_0x200008(rdram, ctx, rt); return;', suffix=READ)
        source = source[:source.rindex('{ const uint32_t target')] + (
            'BZ_D(4) = BZ_D(2); bozo_tail_call(rdram, ctx, rt, 0x300008u); return;\n'
            'func_0x400008(rdram, ctx, rt);\n')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'guarded')
        self.assertLess(text.index('cpu.r[4].ud[0] ='), text.index('memory.transfer = 2u;'))
        checked = verify.guarded_case(text, source, '100008')
        self.assertEqual(checked.count('tailCalls = 1;'), 2)
        self.assertEqual(checked.count('tailCalls = 2;'), 2)
        self.assertNotIn('func_0x400008', checked)
        with self.assertRaises(ValueError):
            verify.guarded_case(text.replace('0x300008u', '0x300010u'), source, '100008')
        broken = source.replace('0x300008u); return;', '0x300008u);')
        self.assertIsNone(lift.lift('100008', broken)[1])

    def test_guarded_tail_return_with_the_same_pc_selects_by_route(self):
        source = conditional_body(prefix=READ, delay=WRITE,
                                  fallthrough='BZ_D(31) = BZ_D(6); func_0x200008(rdram, ctx, rt); return;',
                                  suffix='BZ_D(31) = BZ_D(7);', ret='BZ_D(2) = BZ_D(0); ')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'guarded')
        self.assertIn('return 1u;', text)
        self.assertIn('memory.transfer = 1u;', text)
        self.assertEqual(text.count('func_0x200008(rdram, ctx, rt);'), 1)
        self.assertIn('case 1: func_0x200008(rdram, ctx, rt); return;', text)
        checked = verify.guarded_case(text, source, '100008')
        self.assertEqual(checked.count('tailCalls = 1;'), 2)
        with self.assertRaises(ValueError):
            verify.guarded_case(text.replace('func_0x200008', 'func_0x300008'), source, '100008')

    def test_conditional_transfers_number_destinations_in_source_order(self):
        second = ('{ const bool c = BZ_D(5) == BZ_D(0);  if (c) { goto L_100030; } }\n'
                  'bozo_tail_call(rdram, ctx, rt, 0x300008u); return;\nL_100030:;\n' + WRITE)
        source = conditional_body(fallthrough='func_0x200008(rdram, ctx, rt); return;', suffix=second)
        source = source.replace('        case 0x100008u:',
                                '        case 0x100030u: goto L_100030;\n        case 0x100008u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'guarded')
        self.assertIn('case 2: bozo_tail_call(rdram, ctx, rt, 0x300008u); return;', text)
        self.assertIn('memory.transfer = 2u;', text)
        self.assertEqual(verify.guarded_case(text, source, '100008').count('tailCalls = 2;'), 2)

    def test_guarded_exit_rejects_late_link_overwrite_and_ambiguous_dispatch(self):
        direct = 'func_0x200008(rdram, ctx, rt); return;'
        for source in (conditional_body(fallthrough=direct, ret='BZ_D(31) = BZ_D(6); '),
                       conditional_body(fallthrough='if (BZ_D(3)) ' + direct),
                       conditional_body(fallthrough=direct + '\n' + WRITE)):
            self.assertIsNone(lift.lift('100008', source)[1])

    def test_masked_vector_operation_uses_loaded_lanes_and_preserves_aliasing(self):
        steps = ['bozo::load128(rdram, ctx, rt, BZ_W(4), &BZ_VF(1));',
                 'bozo::vu0::mul(ctx, BZ_VF(1), BZ_VF(1), bozo::vu0::bc(BZ_VF(1), 0), 14);',
                 'bozo::vu0::ftoi(BZ_VF(1), BZ_VF(1), 14, 4);',
                 'bozo::store128(rdram, ctx, rt, BZ_W(5), &BZ_VF(1));']
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertEqual(text.count('cpu.vu0_vf[1] = value0;'), 1)
        self.assertLess(text.index('cpu.vu0_vf[1] = value0;'), text.index('bozo::vu0::mul'))
        self.assertIn('bozo::vu0::mul(&cpu, cpu.vu0_vf[1], cpu.vu0_vf[1], bozo::vu0::bc(cpu.vu0_vf[1], 0), 14)', text)
        self.assertIn('memory.write<Vu0Vector>(object1, 0x0u, cpu.vu0_vf[1])', text)

    def test_vector_copies_preserve_bits_and_use_current_general_register(self):
        steps = ['BZ_D(2) = BZ_D(4);',
                 'std::memcpy(&BZ_VF(3), &BZ_Q(2), 16);',
                 'std::memcpy(&BZ_Q(5), &BZ_VF(3), 16);',
                 'BZ_Q(5) = bozo::mmi::pexew(BZ_Q(5));']
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('std::bit_cast<Vu0Vector>(Gpr128{{value0, cpu.r[2].ud[1]}})', text)
        self.assertIn('std::bit_cast<Gpr128>(value1)', text)
        self.assertIn('bozo::mmi::pexew(value2)', text)

    def test_vector_accumulator_and_scalar_controls_use_the_trial_context(self):
        steps = ['bozo::vu0::writeControl(ctx, rt, 21, BZ_W(4));',
                 'bozo::vu0::mul(ctx, ctx->vu0_acc, BZ_VF(3), bozo::vu0::broadcast(ctx->vu0_i_bits), 15);',
                 'bozo::vu0::madd(ctx, BZ_VF(2), ctx->vu0_acc, BZ_VF(4), BZ_VF(5), 14);',
                 'ctx->vu0_q_bits = bozo::vu0::div(ctx, BZ_VF(2).u[3], BZ_VF(0).u[0]);',
                 'BZ_D(2) = bozo::sx32(bozo::vu0::readControl(ctx, rt, 22));']
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('cpu.vu0_i_bits = uint32_t(cpu.r[4].ud[0]);', text)
        self.assertIn('bozo::vu0::madd(&cpu, cpu.vu0_vf[2], cpu.vu0_acc,', text)
        self.assertIn('cpu.vu0_q_bits = bozo::vu0::div(&cpu,', text)
        self.assertIn('bozo::sx32(cpu.vu0_q_bits)', text)

    def test_runtime_control_access_and_invalid_vector_operands_stay_original(self):
        for step in ('bozo::vu0::writeControl(ctx, rt, 28, BZ_W(4));',
                     'BZ_D(2) = bozo::sx32(bozo::vu0::readControl(ctx, rt, 28));',
                     'bozo::vu0::move(BZ_VF(0), BZ_VF(1), 15);',
                     'bozo::vu0::move(BZ_VF(1), BZ_VF(0), 16);',
                     'bozo::vu0::add(ctx, BZ_VF(2), BZ_VF(1), bozo::vu0::bc(BZ_VF(2), 4), 15);',
                     'std::memcpy(&BZ_VF(3), &BZ_Q(4), 8);',
                     'std::memcpy(&BZ_Q(31), &BZ_VF(2), 16);'):
            self.assertEqual(lift.lift('100008', body(step + '\n'))[0], 'unsupported')

    def test_stack_frame_follows_adjusted_stack_and_copied_locals(self):
        steps = ['BZ_D(29) = bozo::sx32(BZ_W(29) + 0xffffffe0u);',
                 'BZ_D(4) = BZ_D(29) + BZ_D(0);',
                 'bozo::store<uint64_t>(rdram, ctx, rt, (BZ_W(29) + 0x18u), BZ_D(31));',
                 WRITE, 'BZ_D(29) = bozo::sx32(BZ_W(29) + 0x20u);']
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertEqual(text.count('memory.frame('), 1)
        self.assertIn('memory.frame(cpu, -32, 0x20u)', text)
        self.assertIn('memory.write<uint64_t>(object0, 0x18u', text)
        self.assertIn('memory.write<uint32_t>(object0, 0x0u', text)

    def test_reloaded_stack_pointer_is_a_new_object_and_old_alias_stays_bound(self):
        steps = ['BZ_D(4) = BZ_D(29);',
                 'BZ_D(29) = bozo::load<uint64_t>(rdram, ctx, rt, BZ_W(5));',
                 WRITE.replace('BZ_W(4)', 'BZ_W(29)'), WRITE]
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('memory.record(uint32_t(value1), 0, 0x4u)', text)
        self.assertIn('memory.frame(cpu, 0, 0x4u)', text)

    def test_stack_cache_lives_outside_resume_switch_and_is_shared_by_the_chain(self):
        kind, text = lift.lift('100008', chain_body())
        self.assertEqual(kind, 'call')
        self.assertLess(text.index('Bindings bindings;'), text.index('switch (entry)'))
        self.assertEqual(text.count(', &bindings);'), 3)

    def test_partial_words_bind_aligned_fields_and_forward_merges(self):
        steps = ['BZ_D(4) = 0x470000ull;',
                 'BZ_D(2) = bozo::ldl(rdram, ctx, rt, (BZ_W(4) + 0xau), BZ_D(2));',
                 'BZ_D(2) = bozo::ldr(rdram, ctx, rt, (BZ_W(4) + 0x3u), BZ_D(2));',
                 'bozo::swr(rdram, ctx, rt, (BZ_W(5) + 0xffffffffu), BZ_D(2));']
        symbols = {}
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'), symbols)
        self.assertEqual(kind, 'leaf')
        self.assertEqual(symbols, {0x470008: 'field0', 0x470000: 'field1'})
        self.assertIn('bozo::unaligned::ldl(memory.read<uint64_t>(sc3::decomp::globals::field0), 2u,', text)
        self.assertIn('bozo::unaligned::ldr(memory.read<uint64_t>(sc3::decomp::globals::field1), 3u, value1)', text)
        self.assertIn('memory.aligned<4>(cpu, 5, 3u, -4, 0x4u)', text)
        self.assertIn('bozo::unaligned::swr(memory.read<uint32_t>(object0, 0x0u), object0.lane', text)

    def test_scalar_write_preserves_the_loaded_high_lane_for_packed_and_memory_uses(self):
        steps = ['bozo::load128(rdram, ctx, rt, BZ_W(4), &BZ_Q(2));',
                 'BZ_D(2) = BZ_D(2) + BZ_D(5);',
                 'BZ_Q(3) = bozo::mmi::pminw(BZ_Q(2), BZ_Q(4));',
                 'bozo::store128(rdram, ctx, rt, (BZ_W(4) + 0x10u), &BZ_Q(2));']
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('memory.aligned<16>(cpu, 4, 0u, 0, 0x20u)', text)
        self.assertIn('value1 = value0.ud[0] + cpu.r[5].ud[0];', text)
        self.assertEqual(text.count('Gpr128{{value1, value0.ud[1]}}'), 2)
        self.assertLess(text.index('cpu.r[2] = value0;'), text.index('cpu.r[2].ud[0] = value1;'))

    def test_wide_assignment_replaces_scalar_origin_and_keeps_vector_bank_separate(self):
        steps = ['BZ_D(4) = 0x470000ull;', 'BZ_Q(4) = bozo::mmi::psrlw(BZ_Q(5), 1);',
                 'bozo::load128(rdram, ctx, rt, BZ_W(4), &BZ_VF(4));',
                 'bozo::store128(rdram, ctx, rt, BZ_W(6), &BZ_VF(4));']
        symbols = {}
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'), symbols)
        self.assertEqual(kind, 'leaf')
        self.assertEqual(symbols, {})
        self.assertIn('memory.aligned<16>(uint32_t(value1.ud[0]), 0u, 0, 0x10u)', text)
        self.assertIn('memory.write<Vu0Vector>(object1, 0x0u, value2);', text)
        self.assertNotIn('cpu.r[4].ud[0] =', text)

    def test_wide_effects_reject_reserved_registers_unknown_ops_and_store_overflow(self):
        store = 'bozo::store128(rdram, ctx, rt, BZ_W(4), &BZ_Q(2));'
        for step in ('bozo::load128(rdram, ctx, rt, BZ_W(5), &BZ_Q(0));',
                     'bozo::load128(rdram, ctx, rt, BZ_W(5), &BZ_VF(0));',
                     'BZ_Q(31) = bozo::mmi::por(BZ_Q(4), BZ_Q(5));',
                     'BZ_Q(2) = bozo::mmi::unknown(BZ_Q(4), BZ_Q(5));',
                     'BZ_D(4) = bozo::sdl(rdram, ctx, rt, BZ_W(5), BZ_D(2));',
                     'bozo::ldl(rdram, ctx, rt, BZ_W(5), BZ_D(2));',
                     '\n'.join([store] * 128 + ['bozo::sdl(rdram, ctx, rt, BZ_W(5), BZ_D(2));'])):
            self.assertEqual(lift.lift('100008', body(step + '\n'))[0], 'unsupported')

    def test_call_bindings_are_shared_but_registers_are_reloaded(self):
        symbols = {}
        setup = 'BZ_D(4) = 0x470000ull;\n' + WRITE
        finish = 'BZ_D(4) = 0x480000ull;\n' + WRITE
        kind, text = lift.lift('100008', call_body(setup, finish), symbols)
        self.assertEqual(kind, 'call')
        self.assertEqual(symbols, {0x470000: 'field0', 0x480000: 'field1'})
        self.assertIn('cpu.pc + 0x18u;', text)
        self.assertIn('memory.write<uint32_t>(sc3::decomp::globals::field1, uint32_t(cpu.r[2].ud[0]));', text)
        self.assertEqual(text.count('bozo::checkpoint('), 1)
        self.assertEqual(text.count('func_0x200008('), 1)

    def test_call_driver_keeps_both_exit_guards_and_resume_point(self):
        source = call_body(finish='BZ_D(31) = bozo::load<uint64_t>(rdram, ctx, rt, BZ_W(29));',
                           delay='BZ_D(5) = BZ_D(31);', ret='BZ_D(29) = bozo::sx32(BZ_W(29) + 0x10u); ')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call')
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertLess(driver.index('goto L_100020;'), driver.index('original_0x100008'))
        self.assertLess(driver.index('checkpoint('), driver.index('func_0x200008'))
        self.assertLess(driver.index('ctx->pc != 0x100020u || ctx->leaving'), driver.index('L_100020:;'))
        self.assertLess(driver.index('L_100020:;'), driver.index('finish_0x100008'))
        self.assertIn('value2 = value1;', text)
        self.assertIn('cpu.r[31].ud[0] = value0;', text)
        checked, resume = verify.call_case(text, source, '100008')
        self.assertEqual(resume, 'resumes_0x100008')
        self.assertIn('{continuation_0x100008, 0x100020, 8}', checked)
        self.assertEqual(checked.count('simulateCall(ctx);'), 2)
        with self.assertRaises(ValueError):
            verify.call_case(text.replace('func_0x200008', 'func_0x200018'), source, '100008')

    def test_fixed_target_dispatch_uses_the_same_checkpoint_and_resume(self):
        direct = 'func_0x200008(rdram, ctx, rt)'
        dispatch = 'bozo_call_indirect(rdram, ctx, rt, 0x200008u)'
        source = chain_body().replace(direct, dispatch, 1)
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call')
        self.assertEqual(text.count(dispatch), 1)
        self.assertLess(text.index(dispatch), text.index(direct))
        checked, _ = verify.call_case(text, source, '100008')
        self.assertEqual(checked.count('simulateCall(ctx);'), 4)
        for invalid in (dispatch.replace('0x200008u', '0x200018u'), dispatch.replace('0x200008u', 'BZ_W(4)')):
            self.assertEqual(lift.lift('100008', source.replace(dispatch, invalid)), ('checkpoint', None))
        with self.assertRaises(ValueError):
            verify.call_case(text.replace(dispatch, direct), source, '100008')

    def test_dynamic_destination_is_captured_before_link_and_delay_writes(self):
        source = indirect_second_call(chain_body())
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call')
        capture = text.index('memory.transfer = uint32_t(cpu.r[4].ud[0]);')
        link = text.index('cpu.pc + 0x10u;')
        self.assertLess(capture, link)
        self.assertLess(link, text.index('cpu.r[4].ud[0] =', link))
        self.assertIn('return target; }', text)
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertIn('const auto destination = sc3::decomp::runGuarded(', driver)
        self.assertEqual(driver.count('bozo_call_indirect('), 1)
        checked, _ = verify.call_case(text, source, '100008')
        self.assertEqual(checked.count('simulateCall(ctx, target);'), 2)
        for bad in (source.replace('5, target', '5, 0x200008u'), source.replace('rt, target);', 'rt, 0x200008u);'),
                    source.replace('target = BZ_W(4)', 'target = BZ_W(32)')):
            self.assertEqual(lift.lift('100008', bad), ('checkpoint', None))

    def test_guarded_indirect_capture_distinguishes_bypass_from_any_destination(self):
        guard = '{ const bool c = BZ_D(2) == BZ_D(0);  if (c) { goto L_100030; } }'
        source = indirect_second_call(chain_body().replace(WRITE, guard))
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call-guard')
        self.assertIn('return sc3::decomp::skipCall;', text)
        self.assertIn('static uint64_t finish_0x100008(', text)
        self.assertLess(text.index('memory.transfer = sc3::decomp::skipCall;'),
                        text.index('memory.transfer = uint32_t(cpu.r[4].ud[0]);'))
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertLess(driver.index('destination == sc3::decomp::skipCall'),
                        driver.index('static_cast<uint32_t>(destination)'))
        self.assertLess(driver.index('static_cast<uint32_t>(destination)'), driver.rindex('bozo::checkpoint('))
        self.assertEqual(driver.count('bozo_call_indirect('), 1)

    def test_verifier_resumes_guarded_chain_at_indirect_call(self):
        compiler = shutil.which('g++') or shutil.which('clang++')
        engine = Path(os.environ.get('BOZO_ENGINE_DIR') or ROOT / 'BozoEngine')
        if not compiler or not (engine / 'tests/decomp/engine_stubs.h').exists():
            self.skipTest('requires BozoEngine and a C++20 compiler')
        guard = '{ const bool c = BZ_D(4) == BZ_D(0);  if (c) { goto L_100040; } }'
        source = chain_body().replace(READ, guard, 1).replace(READ, READ + '\nL_100040:;\nBZ_D(2) = BZ_D(0);')
        source = source.replace('        case 0x100008u:',
                                '        case 0x100040u: goto L_100040;\n        case 0x100008u:')
        source = indirect_second_call(source)
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call-guard')
        with tempfile.TemporaryDirectory() as temp:
            folder = Path(temp)
            raw, lifted = folder / 'sc3_gen', folder / 'sc3_decomp'
            raw.mkdir()
            lifted.mkdir()
            (folder / 'CMakeCache.txt').write_text('SC3_GEN_FILES:STRING=1\nBOZO_EE_RAM_MB:STRING=32\n')
            (raw / 'sc3_functions.h').write_text('#include "bozo/recomp.h"\n')
            (raw / 'sc3_000.cpp').write_text('static void body_0x100008(args)\n{' + source + '}\n')
            (lifted / 'coverage.txt').write_text('0x00100008 0x00100050 call-guard\n')
            (lifted / 'sc3_000.cpp').write_text(text)
            subprocess.run([sys.executable, '-B', ROOT / 'tests/verify_decomp.py', folder, '--engine', engine,
                            '--cxx', compiler], check=True, timeout=90)

    def test_rejected_calls_publish_no_bindings(self):
        setup = 'BZ_D(4) = 0x470000ull;\n' + WRITE
        valid = call_body(setup)
        for source in (valid.replace('0x100020ull', '0x100024ull'),
                       valid.replace('func_0x200008', 'func_0x200010'),
                       valid.replace('ctx->pc != 0x100020u', 'ctx->pc != 0x100024u'),
                       valid.replace(' || ctx->leaving', ''),
                       call_body(setup, finish='unknown();'),
                       call_body(setup, ret='BZ_D(31) = BZ_D(4); ')):
            symbols = {}
            self.assertEqual(lift.lift('100008', source, symbols), ('checkpoint', None))
            self.assertEqual(symbols, {})

    def test_chain_rebases_links_at_each_resume_and_preserves_repeated_calls(self):
        source = chain_body()
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'call')
        self.assertIn('cpu.pc + 0x18u;', text)
        self.assertIn('cpu.pc + 0x10u;', text)
        self.assertEqual(text.count('Exit::Continue'), 2)
        driver = text.split('static void body_0x100008', 1)[1]
        self.assertLess(driver.index('L_100020:;'), driver.index('finish_0x100008,'))
        self.assertLess(driver.index('finish_0x100008,'), driver.index('L_100030:;'))
        self.assertLess(driver.index('L_100030:;'), driver.index('finish_0x100008_2,'))
        checked, _ = verify.call_case(text, source, '100008')
        self.assertEqual(checked.count('simulateCall(ctx);'), 4)
        self.assertIn('{continuation_0x100008_2, 0x100030, 5}', checked)
        with self.assertRaises(ValueError):
            verify.call_case(text.replace('rt, 5,', 'rt, 6,'), source, '100008')

    def test_chain_requires_ordered_resume_points_and_an_eligible_last_block(self):
        for source in (chain_body().replace('100030', '100010'),
                       chain_body().replace('100030', '100020'),
                       chain_body().replace('100030', '100031'),
                       chain_body().replace('L_100030:;', 'L_100030:;\nunsupported();')):
            self.assertIsNone(lift.lift('100008', source)[1])

    def test_tail_after_multiple_checkpoints_shares_one_final_transfer(self):
        prefix = chain_body().split('{ const uint32_t target')[0].rstrip()
        for dispatch in ('func_0x200008(rdram, ctx, rt);', 'bozo_tail_call(rdram, ctx, rt, 0x210000u);'):
            source = prefix + '\n    BZ_D(31) = BZ_D(6); ' + dispatch + ' return;\n    func_0x100040(rdram, ctx, rt);\n'
            kind, text = lift.lift('100008', source)
            self.assertEqual(kind, 'call-tail')
            self.assertTrue(text.endswith('    ' + dispatch + '\n}'))
            self.assertEqual(text.count('Exit::Continue'), 3)
            self.assertNotIn('func_0x100040', text)
            checked, _ = verify.call_case(text, source, '100008', tail=True)
            self.assertEqual(checked.count('simulateCall(ctx);'), 4)
            self.assertEqual(checked.count('++tailCalls;'), 2)
            with self.assertRaises(ValueError):
                verify.call_case(text, source.replace(dispatch + ' return;', 'func_0x123456(rdram, ctx, rt); return;'),
                                 '100008', tail=True)

    def test_call_does_not_absorb_fallthrough_or_conditional_tail(self):
        prefix = call_body().split('{ const uint32_t target')[0].rstrip()
        for suffix in ('func_0x200008(rdram, ctx, rt);',
                       'if (BZ_D(2)) func_0x200008(rdram, ctx, rt); return;',
                       'func_0x200008(rdram, ctx, rt); return;\n' + WRITE):
            self.assertEqual(lift.lift('100008', prefix + '\n    ' + suffix + '\n')[0], 'checkpoint')

    def test_fixed_fields_are_relative_to_the_owning_storage(self):
        for address, expected in [(0x467100, 'DataField<0x0u>'), (0x46e608, 'FrameField<0x48u>'),
                                  (0x471080, 'HeapField<0xa0u>'), (0x70000024, 'Scratchpad<0x24u>'),
                                  (0x6556bf, 'DataField<0x1ee5bfu>')]:
            self.assertEqual(lift.binding(address), expected)
        for address in (0x4670ff, 0x6556c0, 0x70004000):
            with self.assertRaises(lift.Unsupported):
                lift.binding(address)

    def test_copied_and_adjusted_pointers_share_the_original_object(self):
        steps = [READ, 'BZ_D(5) = BZ_D(4) + BZ_D(0);',
                 'BZ_D(5) = bozo::sx32(BZ_W(5) + 0xfffffffcu);',
                 'BZ_D(4) = BZ_D(6);', WRITE.replace('BZ_W(4)', 'BZ_W(5)'),
                 'BZ_D(5) = bozo::sx32(BZ_W(5) + 0x4u);',
                 WRITE.replace('BZ_W(4)', 'BZ_W(5)'), WRITE]
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertEqual(text.count('memory.record('), 2)
        self.assertIn('memory.record(cpu, 4, -4, 0x28u)', text)
        self.assertIn('memory.write<uint32_t>(object0, 0x4u,', text)
        self.assertIn('memory.record(cpu, 6, 0, 0x4u)', text)

    def test_shared_exit_intersects_all_reaching_constants(self):
        guard = '{ const bool c = BZ_D(3) != BZ_D(0);  if (c) { goto L_100020; } }'
        for address in ('0x46e608', '0x46e60c'):
            steps = [f'BZ_D(4) = {address}ull;', guard, 'BZ_D(4) = 0x46e608ull;']
            source = conditional_body(prefix='BZ_D(4) = 0x46e608ull;',
                                      fallthrough='\n'.join(steps), suffix=WRITE)
            kind, text = lift.lift('100008', source)
            self.assertEqual(kind, 'conditional')
            self.assertEqual(text.count('if (!taken)'), 2)
            self.assertEqual('globals::frameNumber' in text, address == '0x46e608')

    def test_repeated_guards_preserve_store_budget_across_joins(self):
        guard = '{ const bool c = BZ_D(3) != BZ_D(0); if (c) { ' + WRITE + ' goto L_100030; } }'
        for size in (127, 128):
            source = conditional_body(fallthrough='\n'.join([WRITE] * size), suffix=guard + '\nL_100030:;')
            source = source.replace('        case 0x100008u:',
                                    '        case 0x100030u: goto L_100030;\n        case 0x100008u:')
            kind, text = lift.lift('100008', source)
            if size == 127:
                self.assertEqual(kind, 'conditional')
                self.assertIn('if (taken)', text)
            else:
                self.assertIsNone(text)

    def test_crossing_branch_targets_bind_fields_and_skip_only_the_middle_load(self):
        guard = '{ const bool c = BZ_D(3) != BZ_D(0);  if (c) { goto L_100030; } }'
        source = conditional_body(prefix='BZ_D(4) = 0x46e608ull;\n' + WRITE,
                                  fallthrough=guard, suffix=READ + '\nL_100030:;')
        source = source.replace('        case 0x100008u:',
                                '        case 0x100030u: goto L_100030;\n        case 0x100008u:')
        symbols = {}
        kind, text = lift.lift('100008', source, symbols)
        self.assertEqual(kind, 'conditional')
        self.assertIn('globals::frameNumber', text)
        self.assertEqual(text.count('memory.write<'), 1)
        self.assertEqual(text.count('memory.read<'), 1)
        self.assertLess(text.index('goto path_'), text.index('memory.read<'))
        self.assertNotIn('L_1000', text)
        for invalid in (source.replace(READ, 'bozo::mystery();'),
                        source.replace(READ, 'goto L_100020;'),
                        source.replace(READ, 'goto L_100044;')):
            symbols = {}
            self.assertEqual(lift.lift('100008', invalid, symbols), ('unsupported', None))
            self.assertFalse(symbols)

    def test_crossing_join_forgets_changed_bases_and_counts_the_longest_store_path(self):
        guard = '{ const bool c = BZ_D(3) != BZ_D(0); if (c) { BZ_D(4) = BZ_D(6); goto L_100030; } }'
        source = conditional_body(prefix='BZ_D(4) = 0x46e608ull;', fallthrough=guard,
                                  suffix=WRITE + '\nL_100030:;\n' + WRITE)
        source = source.replace('        case 0x100008u:',
                                '        case 0x100030u: goto L_100030;\n        case 0x100008u:')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'conditional')
        self.assertIn('memory.write<uint32_t>(sc3::decomp::globals::frameNumber,', text)
        self.assertIn('memory.record(cpu, 4,', text)
        for size in (127, 128):
            stores = source.replace(WRITE, '\n'.join([WRITE] * size), 1)
            self.assertEqual(lift.lift('100008', stores)[0], 'conditional' if size == 127 else 'unsupported')

    def test_branch_uses_register_before_delay_and_binds_only_on_access(self):
        source = conditional_body(prefix='BZ_D(4) = BZ_D(6);', delay='BZ_D(4) = BZ_D(5);',
                                  fallthrough=READ, ret=WRITE + ' ')
        kind, text = lift.lift('100008', source)
        self.assertEqual(kind, 'conditional')
        self.assertIn('const bool taken = value0 == 0ull;', text)
        self.assertLess(text.index('const bool taken'), text.index('cpu.r[5]'))
        self.assertLess(text.index('cpu.r[4].ud[0] ='), text.index('if (!taken)'))
        self.assertLess(text.index('if (!taken)'), text.index('memory.record('))
        self.assertEqual(text.count('memory.record('), 2)

    def test_taken_delay_and_early_return_have_separate_stores(self):
        early = '{ const uint32_t target = BZ_W(31); ' + WRITE + ' ctx->pc = target; return; }'
        source = conditional_body(likely='BZ_D(4) = 0x46e608ull; ', fallthrough=early, suffix=WRITE)
        symbols = {}
        kind, text = lift.lift('100008', source, symbols)
        self.assertEqual(kind, 'conditional')
        self.assertEqual(symbols, {0x46e608: 'frameNumber'})
        self.assertLess(text.index('memory.write'), text.index('return;'))
        self.assertLess(text.index('return;'), text.index('else'))
        self.assertLess(text.index('else'), text.index('0x46e608ull'))
        self.assertIn('globals::frameNumber', text)

    def test_join_keeps_only_constants_shared_by_both_paths(self):
        for alternate, expected in [('0x46e608', True), ('0x46e60c', False)]:
            source = conditional_body(prefix='BZ_D(4) = 0x46e608ull;',
                                      fallthrough=f'BZ_D(4) = {alternate}ull;', suffix=WRITE)
            kind, text = lift.lift('100008', source)
            self.assertEqual(kind, 'conditional')
            self.assertEqual('globals::frameNumber' in text, expected)
            self.assertEqual('memory.record(' in text, not expected)

    def test_conditional_store_limit_is_per_path(self):
        source = conditional_body(fallthrough='\n'.join([WRITE] * 127), likely=WRITE + ' ', suffix=WRITE)
        self.assertEqual(lift.lift('100008', source)[0], 'conditional')
        self.assertIsNone(lift.lift('100008', source.replace('L_100020:;', 'L_100020:;\n' + WRITE))[1])

    def test_unsupported_branches_leave_no_bindings(self):
        source = conditional_body(prefix='BZ_D(4) = 0x46e608ull;\n' + WRITE, fallthrough=READ)
        for invalid in (source.replace('goto L_100020;', 'goto L_100024;', 1),
                        source.replace('L_100020:;', '').replace(WRITE, 'L_100020:;\n' + WRITE),
                        source.replace(READ, 'BZ_D(31) = BZ_D(2);'),
                        source.replace(READ, 'goto L_100020;'),
                        source.replace('L_100020:;', 'L_100020:;\nbozo::mystery();')):
            symbols = {}
            self.assertIsNone(lift.lift('100008', invalid, symbols)[1])
            self.assertEqual(symbols, {})

    def test_tail_dispatch_must_follow_unconditional_return(self):
        tail = '    bozo_tail_call(rdram, ctx, rt, 0x100020u);\n'
        self.assertEqual(lift.lift('100008', body(READ + '\n') + tail)[0], 'leaf')
        self.assertIsNone(lift.lift('100008', body(tail + READ + '\n'))[1])

    def test_tail_transfer_has_one_shared_dispatch_after_setup(self):
        setup = body().split('    { const uint32_t target')[0] + READ + '\n'
        for dispatch in ('func_0x100020(rdram, ctx, rt);', 'bozo_tail_call(rdram, ctx, rt, 0x100020u);'):
            source = setup + 'BZ_D(31) = BZ_D(2); ' + dispatch + ' return;\n    func_0x100018(rdram, ctx, rt);\n'
            raw = 'static void body_0x100008(args)\n{' + source + '}\n'
            report = {}
            text = lift.convert(raw, {0x100008: 0x100018}, set(), report, {})
            self.assertEqual(report, {0x100008: 'tail'})
            self.assertEqual(text.count(dispatch), 1)
            self.assertNotIn('func_0x100018', text)
            self.assertIn('cpu.r[31].ud[0] = value1;', text)
            self.assertLess(text.index('Exit::Tail'), text.index(dispatch))
            pair = verify.PAIR.search(text)[0]
            self.assertIn('++tailCalls;', verify.tail_case(pair, source))
            for changed in (source.replace('100020', '100024'), source.replace('BZ_D(2)', 'BZ_D(3)')):
                with self.assertRaisesRegex(ValueError, 'destination'):
                    verify.tail_case(pair, changed)

    def test_tail_setup_rejects_resumes_other_calls_and_missing_work(self):
        setup = body().split('    { const uint32_t target')[0]
        tail = 'func_0x100020(rdram, ctx, rt); return;\n'
        for code in (tail, 'func_0x100040(rdram, ctx, rt);\n' + tail,
                     'BZ_D(0) = BZ_D(1); ' + tail, 'BZ_D(4) = BZ_D(6); ' + tail + WRITE):
            self.assertIsNone(lift.lift('100008', setup + code)[1])
        extra = setup.replace('        case 0x100008u:', '        case 0x100014u: goto L_100014;\n        case 0x100008u:')
        self.assertIsNone(lift.lift('100008', extra + READ + '\nL_100014:;\n' + tail)[1])

    def test_verifier_ignores_removed_shards_and_rejects_live_duplicates(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / 'coverage.txt').write_text('0x00102fa0 0x00102fd0 leaf\n')
            pair = 'static void original_0x102fa0(args) {\n}\nstatic void body_0x102fa0(args) {\n}\n'
            for name in ('sc3_000.cpp', 'sc3_001.cpp'):
                (folder / name).write_text(pair)
            out = io.StringIO()
            verify.write_cases(folder, 1, out)
            self.assertEqual(out.getvalue().count('static void original_0x102fa0('), 1)
            self.assertIn('leaf_0x102fa0', out.getvalue())
            with self.assertRaisesRegex(ValueError, 'duplicate lifted body'):
                verify.write_cases(folder, 2, io.StringIO())

    def test_library_report_explains_empty_symbol_map(self):
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / 'CMakeCache.txt').write_text('SC3_SYMBOL_MAP:FILEPATH=\n')
            result = subprocess.run([sys.executable, libraries.__file__, tmp], text=True, capture_output=True)
            self.assertEqual(result.returncode, 2)
            self.assertIn('SC3_SYMBOL_MAP', result.stderr)
            self.assertNotIn('Traceback', result.stderr)

    def test_library_signatures_keep_all_names_and_lengths(self):
        with tempfile.TemporaryDirectory() as tmp:
            engine = Path(tmp)
            lib = engine / 'runtime/decomp/lib'
            lib.mkdir(parents=True)
            with self.assertRaisesRegex(ValueError, 'no shared'):
                libraries.signatures(engine)
            (lib / 'example.cpp').write_text(
                'SHARED_ROUTINE(first, SHARED_SIG(0x1234ull, 0x8), leaf, v0, "")\n'
                'SHARED_ROUTINE(other, SHARED_SIG(0x1234ull, 0x8), leaf, v0, "")\n'
                'SHARED_ROUTINE(longer, SHARED_SIG(0x1234ull, 0x10), calls, v0, "")\n')
            self.assertEqual(libraries.signatures(engine), {(0x1234, 8): {'first', 'other'}, (0x1234, 16): {'longer'}})

    def test_return_delay_slot_reads_previous_result(self):
        kind, text = lift.lift('100008', body(READ + '\n', WRITE + ' '))
        self.assertEqual(kind, 'leaf')
        self.assertIn('const auto object0 = memory.record(cpu, 4, 0, 0x24u);', text)
        self.assertIn('bozo::sx32(memory.read<uint32_t>(object0, 0x20u))', text)
        self.assertIn('memory.write<uint32_t>(object0, 0x0u, uint32_t(value0))', text)
        self.assertIn('cpu.r[2].ud[0] = value0;', text)

    def test_fpu_bits_and_multiple_definitions(self):
        kind, text = lift.lift('100008', body('BZ_F(0) = BZ_F(12);\nBZ_F(0) = BZ_F(0) ^ 0x1u;\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('const uint32_t value1 = value0 ^ 0x1u;', text)
        self.assertEqual(text.count('cpu.fu[0] ='), 1)

    def test_interleaved_views_rebase_signed_fields_and_follow_register_versions(self):
        steps = [READ, WRITE.replace('BZ_W(4)', 'BZ_W(5)'),
                 READ.replace('0x20u', '0xfffffffcu').replace('uint32_t', 'uint16_t'),
                 'BZ_D(4) = BZ_D(2);', WRITE]
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertEqual(text.count('memory.record(cpu,'), 2)
        self.assertEqual(text.count('memory.record(uint32_t('), 1)
        self.assertIn('object0 = memory.record(cpu, 4, -4, 0x28u)', text)
        self.assertIn('memory.read<uint32_t>(object0, 0x24u)', text)
        self.assertIn('memory.write<uint32_t>(object1, 0x0u, uint32_t(value0))', text)
        self.assertIn('memory.read<uint16_t>(object0, 0x0u)', text)
        self.assertLess(text.index('value3 = value2'), text.index('object2 = memory.record(uint32_t(value2)'))
        self.assertIn('memory.write<uint32_t>(object2, 0x0u, uint32_t(value2))', text)

    def test_signed_shifts_and_comparisons_use_current_register_width(self):
        steps = ['BZ_D(2) = BZ_D(4);',
                 'BZ_D(3) = bozo::sx32(static_cast<uint32_t>(BZ_SW(2) >> 31));',
                 'BZ_D(2) = BZ_SD(2) < 0ll ? 1u : 0u;',
                 'BZ_D(4) = BZ_D(0) < BZ_D(2) ? 1u : 0u;']
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
        self.assertEqual(kind, 'leaf')
        self.assertIn('int32_t(value0) >> 31', text)
        self.assertIn('int64_t(value0) < 0ll ? 1u : 0u', text)
        self.assertIn('0ull < value2 ? 1u : 0u', text)

    def test_fpu_helpers_use_the_trial_context_and_forward_float_bits(self):
        for operation in ('add', 'sub', 'mul', 'div'):
            steps = ['BZ_F(2) = bozo::ps2f::fromInt(BZ_F(4));',
                     f'BZ_F(2) = bozo::f{operation}(ctx, BZ_F(2), BZ_F(0));',
                     'BZ_F(0) = bozo::ps2f::toInt(BZ_F(2));']
            kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'))
            self.assertEqual(kind, 'leaf')
            self.assertIn('bozo::ps2f::fromInt(cpu.fu[4])', text)
            self.assertIn(f'bozo::f{operation}(&cpu, value0, cpu.fu[0])', text)
            self.assertIn('bozo::ps2f::toInt(value1)', text)

    def test_integer_products_and_division_use_distinct_accumulators(self):
        steps = ['BZ_D(2) = bozo::mult(ctx->hi, ctx->lo, BZ_W(4), BZ_W(5));',
                 'bozo::divu(ctx->hi1, ctx->lo1, BZ_W(2), BZ_W(6));',
                 'BZ_D(3) = ctx->lo1;']
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n', 'BZ_D(2) = ctx->hi; '))
        self.assertEqual(kind, 'leaf')
        self.assertIn('bozo::mult(cpu.hi, cpu.lo, uint32_t(cpu.r[4].ud[0]), uint32_t(cpu.r[5].ud[0]))', text)
        self.assertIn('bozo::divu(cpu.hi1, cpu.lo1, uint32_t(value0), uint32_t(cpu.r[6].ud[0]))', text)
        self.assertIn('value2 = cpu.lo1;', text)
        self.assertIn('value3 = cpu.hi;', text)

    def test_conditional_move_reads_previous_destination_and_invalidates_its_binding(self):
        steps = ['BZ_D(4) = 0x470000ull;', 'BZ_D(2) = BZ_D(5);',
                 'if (BZ_D(2) != 0) BZ_D(4) = BZ_D(2);', WRITE]
        symbols = {}
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'), symbols)
        self.assertEqual(kind, 'leaf')
        self.assertIn('value2 = value1 != 0 ? value1 : value0;', text)
        self.assertIn('memory.record(uint32_t(value2)', text)
        self.assertEqual(symbols, {})

    def test_scalar_accumulator_and_condition_are_read_at_instruction_time(self):
        steps = ['BZ_F(2) = BZ_F(4) & 0x7FFFFFFFu;',
                 'ctx->facc = bozo::fmul(ctx, BZ_F(2), BZ_F(5));',
                 'BZ_F(6) = bozo::fmadd(ctx, ctx->facc, BZ_F(2), BZ_F(2));',
                 'bozo::fcompare(ctx, bozo::ps2f::le(BZ_F(6), BZ_F(2)));']
        source = conditional_body(prefix='\n'.join(steps),
                                  delay='bozo::fcompare(ctx, bozo::ps2f::eq(BZ_F(4), BZ_F(5)));',
                                  fallthrough='BZ_F(0) = bozo::ps2f::min(BZ_F(6), BZ_F(2));')
        kind, text = lift.lift('100008', source.replace('BZ_D(4) == BZ_D(0)', '!bozo::fcond(ctx)'))
        self.assertEqual(kind, 'conditional')
        self.assertIn('cpu.facc = bozo::fmul(&cpu, value0, cpu.fu[5]);', text)
        self.assertIn('bozo::fmadd(&cpu, cpu.facc, value0, value0)', text)
        self.assertIn('bozo::fcompare(&cpu, bozo::ps2f::le(value2, value0));', text)
        self.assertLess(text.index('taken = !bozo::fcond(&cpu)'), text.index('bozo::ps2f::eq'))
        self.assertIn('bozo::ps2f::min(cpu.fu[6], cpu.fu[2])', text)

    def test_mixed_accumulators_and_unguarded_register_effects_stay_original(self):
        for statement in ('bozo::div(ctx->hi1, ctx->lo, BZ_W(4), BZ_W(5))',
                          'BZ_D(4) = bozo::mult(ctx->hi, ctx->lo1, BZ_W(4), BZ_W(5))',
                          'if (BZ_D(2) == 0) BZ_D(0) = BZ_D(2)',
                          'if (BZ_D(2) != 0) BZ_D(31) = BZ_D(2)',
                          'ctx->facc = bozo::fother(ctx, BZ_F(4), BZ_F(5))',
                          'bozo::fcompare(ctx, bozo::ps2f::lt(BZ_D(0), BZ_F(2)))'):
            with self.subTest(statement=statement):
                self.assertEqual(lift.lift('100008', body(statement + ';\n'))[0], 'unsupported')

    def test_unknown_helpers_and_conditional_effects_stay_original(self):
        for expr in ('bozo::fother(ctx, BZ_F(0), BZ_F(2))',
                     'bozo::fadd(other, BZ_F(0), BZ_F(2))',
                     'BZ_D(3) < 0x1ull ? BZ_D(1) : BZ_D(2)'):
            self.assertEqual(lift.lift('100008', body(f'BZ_D(2) = {expr};\n'))[0], 'unsupported')

    def test_multiple_stores_include_the_return_delay_slot(self):
        statements = (WRITE + '\n') * 7 + 'BZ_D(2) = BZ_D(5);\n'
        kind, text = lift.lift('100008', body(statements, WRITE + ' '))
        self.assertEqual(kind, 'leaf')
        self.assertEqual(text.count('memory.write<uint32_t>'), 8)
        self.assertIn('uint32_t(value7)', text)

    def test_header_address_alone_does_not_select_a_replacement(self):
        for address in lift.HEAP_HEADERS.keys() | lift.HEAP_OPERATIONS.keys() | lift.RING_OPERATIONS.keys():
            changed = body(READ + '\n').replace('100008', address)
            self.assertEqual(lift.lift(address, changed)[0], 'leaf')

    def test_store_limit_includes_the_delay_slot(self):
        steps = [WRITE.replace('BZ_W(4)', f'(BZ_W(4) + 0x{i * 4:x}u)') for i in range(1, 129)]
        kind, text = lift.lift('100008', body('\n'.join(steps[:127]) + '\n', WRITE + ' '))
        self.assertEqual(kind, 'leaf')
        self.assertIn('memory.record(cpu, 4, 0, 0x200u)', text)
        self.assertEqual(text.count('memory.write<uint32_t>'), 128)
        self.assertEqual(lift.lift('100008', body('\n'.join(steps) + '\n', WRITE + ' ')), ('unsupported', None))

    def test_load_after_store_preserves_order(self):
        kind, text = lift.lift('100008', body(WRITE + '\n' + READ + '\n', WRITE + ' '))
        self.assertEqual(kind, 'leaf')
        self.assertLess(text.index('memory.write'), text.index('memory.read'))
        self.assertLess(text.index('memory.read'), text.rindex('memory.write'))
        self.assertIn('uint32_t(value1)', text)

    def test_constant_global_bases_are_folded_until_reassigned(self):
        setup = 'BZ_D(4) = 0x470000ull;\n'
        read_frame = READ.replace('0x20u', '0xffffe608u')
        symbols = {}
        kind, text = lift.lift('100008', body(setup + read_frame + '\nBZ_D(4) = BZ_D(6);\n', WRITE + ' '), symbols)
        self.assertEqual(kind, 'leaf')
        self.assertEqual(symbols, {0x46e608: 'frameNumber'})
        self.assertIn('memory.read<uint32_t>(sc3::decomp::globals::frameNumber)', text)
        self.assertIn('memory.record(cpu, 6, 0, 0x4u)', text)
        self.assertIn('memory.write<uint32_t>(object0, 0x0u,', text)
        kind, text = lift.lift('100008', body('BZ_D(4) = 0x46e608ull;\n', WRITE + ' '), symbols)
        self.assertIn('memory.write<uint32_t>(sc3::decomp::globals::frameNumber', text)
        self.assertEqual(len(symbols), 1)

    def test_scratchpad_bindings_stop_at_the_device_boundary(self):
        symbols = {}
        steps = ['BZ_D(4) = 0x70000004ull;', READ,
                 'BZ_D(4) = 0x70000030ull;', WRITE,
                 'BZ_D(4) = 0x70003fffull;', WRITE,
                 'BZ_D(4) = 0x70004000ull;', WRITE,
                 'BZ_D(4) = 0x12000000ull;', WRITE]
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'), symbols)
        self.assertEqual(kind, 'leaf')
        self.assertEqual(symbols, {0x70000024: 'shadowTask', 0x70000030: 'movieState', 0x70003fff: 'field2'})
        self.assertIn('memory.read<uint32_t>(sc3::decomp::globals::shadowTask)', text)
        self.assertIn('memory.write<uint32_t>(sc3::decomp::globals::movieState', text)
        self.assertEqual(text.count('memory.record('), 2)

    def test_mesh_lighting_requires_the_matching_body(self):
        kind, text = lift.lift('10af28', body(READ + '\n').replace('0x100008u', '0x10af28u'))
        self.assertEqual(kind, 'leaf')
        self.assertNotIn('copyMeshLights', text)

    def test_dynamic_heap_and_rejected_bodies_do_not_create_global_symbols(self):
        symbols = {}
        kind, text = lift.lift('100008', body('BZ_D(4) = 0x6556c0ull;\n', WRITE + ' '), symbols)
        self.assertEqual(kind, 'leaf')
        self.assertNotIn('globals::', text)
        kind, _ = lift.lift('100008', body('BZ_D(4) = 0x480000ull;\n' + WRITE + '\ngoto L_bad;\n'), symbols)
        self.assertEqual(kind, 'unsupported')
        self.assertEqual(symbols, {})

    def test_computed_globals_follow_word_wrap_copies_and_reassignment(self):
        steps = ['BZ_D(2) = 0x470000ull;',
                 'BZ_D(2) = bozo::sx32(BZ_W(2) + 0xffffe608u);',
                 'BZ_D(4) = BZ_D(2);', WRITE,
                 'BZ_D(4) = 0x460000ull;', 'BZ_D(4) = BZ_D(4) | 0xe60cull;', WRITE,
                 'BZ_D(4) = bozo::sx32(BZ_W(6) + 0xffffe608u);', WRITE]
        symbols = {}
        kind, text = lift.lift('100008', body('\n'.join(steps) + '\n'), symbols)
        self.assertEqual(kind, 'leaf')
        self.assertEqual(symbols, {0x46e608: 'frameNumber', 0x46e60c: 'finishCount'})
        self.assertEqual(text.count('memory.record('), 1)
        self.assertIn('memory.record(cpu, 6, -6648, 0x4u)', text)
        self.assertIn('FrameField<0x48u>{}.writeAddress(cpu, 2);', text)

    def test_unsupported_effects_keep_original(self):
        for statement in ('bozo_syscall(rdram, ctx, rt, 0x0u);', 'goto L_100014;', 'BZ_D(31) = BZ_D(4);',
                          'BZ_D(2) = bozo::mystery(BZ_W(4));', '\n'.join([WRITE] * 129),
                          'BZ_D(3) = 0x10000000ull;', 'if (bozo::checkpoint(rdram, ctx, rt, 8, 0x100008u)) return;'):
            with self.subTest(statement=statement):
                self.assertIsNone(lift.lift('100008', body(statement + '\n'))[1])
        extra = body(READ + '\n').replace('default:', 'case 0x10000cu: break;\n        default:')
        self.assertIsNone(lift.lift('100008', extra)[1])

    def test_inventory_needs_no_symbol_and_excludes_externals(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp)
            out = folder / 'out'
            source = folder / 'sc3_000.cpp'
            table = folder / 'sc3_table.cpp'
            source.write_text('static void body_0x100008(args)\n{' + body(READ + '\n') + '}\n')
            row = '    {0x100008u, 0x100010u, resume_0x100008},\n'
            table.write_text(row)
            lift.generate(folder, out, [source])
            self.assertIn('original_0x100008', (out / source.name).read_text())
            self.assertTrue((out / 'coverage.txt').read_text().endswith(' leaf\n'))
            table.write_text(row + '    {0x100008u, 1u},\n')
            lift.generate(folder, out, [source])
            self.assertNotIn('original_0x100008', (out / source.name).read_text())
            self.assertTrue((out / 'coverage.txt').read_text().endswith(' external\n'))
            with self.assertRaisesRegex(ValueError, 'missing bodies'):
                lift.generate(folder, out, [])
            with self.assertRaisesRegex(ValueError, 'duplicate body'):
                lift.generate(folder, out, [source, source])
