#!/usr/bin/env python3
"""Soulcalibur III (portage) : vérifier le déterminisme sur un autre PC.

Deux commandes, lancées sur le PC de Harry (Linux) :

  python3 sc3_verification.py prepare "<dossier du jeu>"
      Prépare le paquet à envoyer. Il faut avoir enregistré une partie avant (Enregistrer.bat :
      enregistrement.txt et enregistrement_journal.txt dans le dossier du jeu). Écrit dans le dossier du jeu :
        - verification_carte\\        la carte mémoire de départ (copie de celle du préfixe)
        - verification_reference.txt la référence : empreintes SHA-256 des fichiers du jeu, de la partie, et les
                                     empreintes de l'état du jeu notées pendant la partie
        - Verification.bat           le seul lanceur à donner à l'autre personne
        - VERIFICATION_README.txt    ses consignes (anglais et français)
      Ensuite : lancer Verification.bat une fois chez soi (contrôle du paquet), puis
      « python3 sc3_verification.py check "<dossier du jeu>" » doit dire OK, avant d'envoyer le dossier.

  python3 sc3_verification.py package "<dossier du jeu>" "<dossier de test>"
      Le dossier à envoyer, à part et en anglais : sc3.exe, SCES_533.12, disc.iso, packs (liens, sans place en
      plus si même disque), la partie (replay.txt), la carte de départ (card), la référence, Verification.bat
      (deux rejeux puis le verdict par PowerShell : OK / NOT OK, et RESULT.txt à renvoyer), README.txt.

  python3 sc3_verification.py check "<dossier>"
      Le verdict, à partir de ce que l'autre personne renvoie (verification_resultat.txt, combat_1.txt,
      combat_2.txt, posés dans <dossier> à côté de verification_reference.txt) : même version ? ses deux rejeux
      identiques entre eux ? identiques à la partie de référence ? Sinon, la première image différente.
"""
import hashlib
import os
import re
import shutil
import sys

HASH_LINE = re.compile(r'\[state\] hash frame (\d+) guest ([0-9a-f]{16})')
FILES = ['sc3.exe', 'SCES_533.12', 'disc.iso', 'enregistrement.txt']


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for block in iter(lambda: f.read(1 << 20), b''):
            h.update(block)
    return h.hexdigest().upper()


def state_hashes(path):
    out = {}
    if os.path.exists(path):
        with open(path, encoding='utf-8', errors='replace') as f:
            for line in f:
                m = HASH_LINE.search(line)
                if m:
                    out[int(m.group(1))] = m.group(2)
    return out


def card_folder(game):
    # The prefix's user folder: <prefix>/drive_c/users/<user>/AppData/Roaming/SoulCaliburIII_Recomp/resurrected-arcade-edition
    drive_c = os.path.abspath(os.path.join(game, '..', '..'))
    users = os.path.join(drive_c, 'users')
    if os.path.isdir(users):
        for user in sorted(os.listdir(users)):
            p = os.path.join(users, user, 'AppData', 'Roaming', 'SoulCaliburIII_Recomp', 'resurrected-arcade-edition')
            if os.path.isdir(p):
                return p
    return None


BAT = r'''@echo off
rem Soulcalibur III (PC port): determinism check. Replays the recorded match twice (no input needed) and writes
rem the results: verification_resultat.txt, combat_1.txt, combat_2.txt. Send those three files back.
rem Soulcalibur III (portage) : verification du determinisme. Rejoue deux fois la partie enregistree, sans rien
rem toucher, et ecrit verification_resultat.txt, combat_1.txt, combat_2.txt : renvoyer ces trois fichiers.
cd /d "%~dp0"
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set BOZO_STATE_HASH=60
set SC3_TRACE_SCENE=1
echo sc3_verification 1> "%~dp0verification_resultat.txt"
powershell -NoProfile -Command "'cpu ' + (Get-CimInstance Win32_Processor | Select-Object -First 1).Name; 'os ' + (Get-CimInstance Win32_OperatingSystem).Caption; foreach ($f in 'sc3.exe','SCES_533.12','disc.iso','enregistrement.txt') { if (Test-Path $f) { 'sha256 ' + $f + ' ' + (Get-FileHash -Algorithm SHA256 $f).Hash } else { 'missing ' + $f } }" 1>> "%~dp0verification_resultat.txt" 2>&1
for %%P in (1 2) do (
  if exist "%~dp0verification_cartes" rmdir /s /q "%~dp0verification_cartes"
  xcopy /e /i /q /y "%~dp0verification_carte" "%~dp0verification_cartes" >nul
  "%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%~dp0verification_cartes" --pad-script "%~dp0enregistrement.txt" --quit-after QUIT 2> "%~dp0combat_%%P.txt"
)
echo done 1>> "%~dp0verification_resultat.txt"
'''

README = '''Soulcalibur III - Resurrected Arcade Edition, PC port: determinism check
=======================================================================

Thank you for helping! This checks that the game computes exactly the same match on your PC as on mine
(needed for online play with rollback).

1. Put your own Soulcalibur III R-AE 0.3 disc image in this folder, named disc.iso
   (it must be the very same version as mine: the check compares their SHA-256).
2. Double-click Verification.bat. The game opens and replays a recorded match by itself, twice
   (a few minutes; it may run faster than normal). Do not touch anything. It closes by itself.
3. Send me back these three files from this folder:
   verification_resultat.txt, combat_1.txt, combat_2.txt

Nothing is installed and nothing is written outside this folder.

---

Soulcalibur III - Resurrected Arcade Edition, portage PC : vérification du déterminisme

1. Mettre sa propre image du disque R-AE 0.3 dans ce dossier, sous le nom disc.iso (exactement la même version :
   la vérification compare leur SHA-256).
2. Double-cliquer sur Verification.bat : le jeu rejoue tout seul une partie enregistrée, deux fois (quelques
   minutes ; il peut aller plus vite que la normale). Ne rien toucher ; il se ferme tout seul.
3. Renvoyer ces trois fichiers du dossier : verification_resultat.txt, combat_1.txt, combat_2.txt
'''


def prepare(game):
    record = os.path.join(game, 'enregistrement.txt')
    journal = os.path.join(game, 'enregistrement_journal.txt')
    if not os.path.exists(record) or not os.path.exists(journal):
        sys.exit('pas de partie enregistrée (Enregistrer.bat : enregistrement.txt et enregistrement_journal.txt)')
    hashes = state_hashes(journal)
    if not hashes:
        sys.exit("enregistrement_journal.txt n'a pas d'empreintes ([state] hash) : refaire l'enregistrement avec le dernier Enregistrer.bat")
    frames = 0
    with open(journal, encoding='utf-8', errors='replace') as f:
        for line in f:
            m = re.search(r'\[window\] (\d+) game frames in', line)
            if m:
                frames = int(m.group(1))
    last = max(hashes)
    quit_after = max(frames, last) + 3
    card = card_folder(game)
    if not card:
        sys.exit('carte mémoire introuvable (AppData/Roaming/SoulCaliburIII_Recomp/resurrected-arcade-edition du préfixe)')
    target = os.path.join(game, 'verification_carte')
    if os.path.exists(target):
        shutil.rmtree(target)
    shutil.copytree(card, target)
    print(f'carte copiée : {card} -> {target}')
    with open(os.path.join(game, 'verification_reference.txt'), 'w', encoding='utf-8') as out:
        out.write('sc3_verification reference\n')
        for name in FILES:
            p = os.path.join(game, name)
            if os.path.exists(p):
                print(f'empreinte de {name}…', flush=True)
                out.write(f'sha256 {name} {sha256(p)}\n')
            else:
                out.write(f'missing {name}\n')
        out.write(f'frames {quit_after}\n')
        for frame in sorted(hashes):
            out.write(f'state {frame} {hashes[frame]}\n')
    with open(os.path.join(game, 'Verification.bat'), 'w', newline='\r\n', encoding='ascii') as f:
        f.write(BAT.replace('QUIT', str(quit_after)))
    with open(os.path.join(game, 'VERIFICATION_README.txt'), 'w', newline='\r\n', encoding='utf-8') as f:
        f.write(README)
    print(f'référence : {len(hashes)} empreintes, partie de {quit_after} images ; Verification.bat et VERIFICATION_README.txt écrits')
    print('Ensuite : lancer Verification.bat une fois ici, puis « check » sur ce dossier doit dire OK, avant d\'envoyer le dossier.')


def read_reference(path):
    files, states, frames = {}, {}, 0
    with open(path, encoding='utf-8') as f:
        for line in f:
            parts = line.split()
            if len(parts) == 3 and parts[0] == 'sha256':
                files[parts[1]] = parts[2]
            elif len(parts) == 2 and parts[0] == 'missing':
                files[parts[1]] = None
            elif len(parts) == 2 and parts[0] == 'frames':
                frames = int(parts[1])
            elif len(parts) == 3 and parts[0] == 'state':
                states[int(parts[1])] = parts[2]
    return files, states, frames


def compare(a, b):
    """(images comparées, première image différente ou None)."""
    common = sorted(set(a) & set(b))
    for frame in common:
        if a[frame] != b[frame]:
            return len(common), frame
    return len(common), None


def check(folder):
    ref_path = os.path.join(folder, 'verification_reference.txt')
    if not os.path.exists(ref_path):
        sys.exit('verification_reference.txt absent (le préparer avec « prepare »)')
    files, ref_states, frames = read_reference(ref_path)
    ok = True
    result = os.path.join(folder, 'verification_resultat.txt')
    theirs = {}
    if os.path.exists(result):
        with open(result, encoding='utf-8', errors='replace') as f:
            for line in f:
                parts = line.strip().split(' ', 2)
                if parts[0] == 'sha256' and len(parts) == 3:
                    theirs[parts[1]] = parts[2].strip().upper()
                elif parts[0] in ('cpu', 'os'):
                    print(f'{parts[0]} : {line.strip()[len(parts[0]) + 1:]}')
                elif parts[0] == 'missing' and len(parts) >= 2:
                    theirs[parts[1]] = None
    else:
        print('verification_resultat.txt absent : version non vérifiée')
        ok = False
    print('-- Même version ?')
    if os.path.exists(result) and not theirs:
        print('  non vérifiée : pas de PowerShell sur ce PC (Wine ?) — normal pour le contrôle chez Harry, pas chez l\'autre')
    for name in (FILES if theirs or not os.path.exists(result) else []):
        mine, other = files.get(name), theirs.get(name)
        if other is None and name not in theirs:
            print(f'  {name} : non vérifié')
            ok = False
        elif mine == other and mine:
            print(f'  {name} : identique')
        else:
            print(f'  {name} : DIFFÉRENT ({other} au lieu de {mine})')
            ok = False
    runs = [state_hashes(os.path.join(folder, f'combat_{i}.txt')) for i in (1, 2)]
    print('-- Les deux rejeux identiques entre eux ?')
    n, diff = compare(runs[0], runs[1])
    if n == 0:
        print('  pas d\'empreintes (combat_1.txt / combat_2.txt absents ou vides)')
        ok = False
    elif diff is None:
        print(f'  oui ({n} empreintes sur {n})')
    else:
        print(f'  NON : première différence à l\'image {diff}')
        ok = False
    for i, run in enumerate(runs, 1):
        print(f'-- Rejeu {i} identique à la partie de référence ?')
        n, diff = compare(run, ref_states)
        missing = len(set(ref_states) - set(run))
        if n == 0:
            print('  pas d\'empreintes communes')
            ok = False
        elif diff is None and missing == 0:
            print(f'  oui ({n} empreintes sur {len(ref_states)}, jusqu\'à l\'image {max(ref_states)})')
        elif diff is None:
            print(f'  identique sur {n} empreintes, mais {missing} de la référence manquent (rejeu arrêté trop tôt ?)')
            ok = False
        else:
            print(f'  NON : première différence à l\'image {diff} (identique avant). Pour voir quels octets : BOZO_STATE_DUMP à cette image des deux côtés')
            ok = False
    print('== VERDICT : ' + ('OK — même partie, au bit près, sur ce PC' if ok else 'PAS OK (voir ci-dessus)'))
    return 0 if ok else 1



# ---- package: a separate, light folder for another PC (English), with its own verdict --------------------------------

TEST_BAT = r"""@echo off
rem Soulcalibur III R-AE (PC port) - determinism test. Double-click; touch nothing until it says DONE.
cd /d "%~dp0"
echo.
echo Soulcalibur III R-AE - determinism test
echo The game replays a recorded match twice by itself (a few minutes). Do not touch anything.
echo.
set SC3_TEXTURE_CACHE_GB=2
set PS2X_DETERMINISTIC=1
set BOZO_STATE_HASH=60
set SC3_TRACE_SCENE=1
set PS2X_USER_DIR=%~dp0user
for %%P in (1 2) do (
  echo Replay %%P of 2...
  if exist "%~dp0card_copy" rmdir /s /q "%~dp0card_copy"
  xcopy /e /i /q /y "%~dp0card" "%~dp0card_copy" >nul
  "%~dp0sc3.exe" --elf "%~dp0SCES_533.12" --iso "%~dp0disc.iso" --card-dir "%~dp0card_copy" --pad-script "%~dp0replay.txt" --quit-after QUIT 2> "%~dp0run_%%P.txt"
)
echo.
find "[state] hash" "%~dp0run_1.txt" >nul || (
  echo The game did not run correctly. Please send back run_1.txt from this folder.
  pause
  exit /b 1
)
echo Checking...
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0verify.ps1"
if errorlevel 1 (
  echo.
  echo Could not run the check. Please send back run_1.txt and run_2.txt instead.
)
echo.
echo DONE. Please send back the file RESULT.txt from this folder.
pause
"""

VERIFY_PS1 = r"""# Soulcalibur III R-AE (PC port): compares the two replays with each other and with the reference match.
# Windows PowerShell 5.1 or later. Writes RESULT.txt.
Set-Location -LiteralPath $PSScriptRoot
$refSha = @{}
$refStates = @{}
foreach ($line in Get-Content -LiteralPath 'reference.txt') {
    $p = $line -split ' '
    if ($p[0] -eq 'sha256') { $refSha[$p[1]] = $p[2] }
    elseif ($p[0] -eq 'state') { $refStates[[int]$p[1]] = $p[2] }
}
function Get-States([string]$file) {
    $h = @{}
    if (Test-Path -LiteralPath $file) {
        foreach ($m in (Select-String -LiteralPath $file -Pattern '\[state\] hash frame (\d+) guest ([0-9a-f]{16})')) {
            $h[[int]$m.Matches[0].Groups[1].Value] = $m.Matches[0].Groups[2].Value
        }
    }
    return $h
}
function Compare-States($a, $b, [string]$name) {
    $common = @($a.Keys | Where-Object { $b.ContainsKey($_) } | Sort-Object)
    if ($common.Count -eq 0) { return "$name : FAIL (no checkpoints)" }
    foreach ($k in $common) {
        if ($a[$k] -ne $b[$k]) { return "$name : FAIL (different from frame $k)" }
    }
    $missing = @($b.Keys | Where-Object { -not $a.ContainsKey($_) }).Count
    if ($missing -gt 0) { return "$name : FAIL (same on $($common.Count) checkpoints, $missing missing)" }
    return "$name : OK ($($common.Count) checkpoints identical)"
}
$out = New-Object System.Collections.Generic.List[string]
$ok = $true
$out.Add('sc3_determinism_result')
try { $out.Add('cpu ' + (Get-CimInstance Win32_Processor | Select-Object -First 1).Name) } catch { $out.Add('cpu unknown') }
try { $out.Add('os ' + (Get-CimInstance Win32_OperatingSystem).Caption) } catch { $out.Add('os unknown') }
foreach ($f in @('sc3.exe', 'SCES_533.12', 'disc.iso', 'replay.txt')) {
    if (Test-Path -LiteralPath $f) {
        $h = (Get-FileHash -Algorithm SHA256 -LiteralPath $f).Hash
        $out.Add("sha256 $f $h")
        if ($h -ne $refSha[$f]) { $ok = $false; $out.Add("check file $f : FAIL (not the same file)") }
        else { $out.Add("check file $f : OK") }
    } else { $ok = $false; $out.Add("check file $f : FAIL (missing)") }
}
$r1 = Get-States 'run_1.txt'
$r2 = Get-States 'run_2.txt'
foreach ($line in @((Compare-States $r1 $r2 'replay 1 vs replay 2'), (Compare-States $r1 $refStates 'replay 1 vs reference'), (Compare-States $r2 $refStates 'replay 2 vs reference'))) {
    $out.Add("check $line")
    if ($line -notmatch ': OK ') { $ok = $false }
}
if ($ok) { $verdict = 'VERDICT OK - same match, bit for bit, on this PC' } else { $verdict = 'VERDICT NOT OK - see the lines above' }
$out.Add($verdict)
foreach ($k in ($r1.Keys | Sort-Object)) { $out.Add("run1 $k $($r1[$k])") }
foreach ($k in ($r2.Keys | Sort-Object)) { $out.Add("run2 $k $($r2[$k])") }
$out | Set-Content -LiteralPath 'RESULT.txt' -Encoding Ascii
Write-Host ''
foreach ($line in $out) { if ($line -like 'check *' -or $line -like 'cpu *') { Write-Host $line } }
Write-Host ''
if ($ok) { Write-Host $verdict -ForegroundColor Green } else { Write-Host $verdict -ForegroundColor Red }
exit 0
"""

TEST_README = """Soulcalibur III - Resurrected Arcade Edition, native PC port: determinism test
==============================================================================

Thank you for helping! This checks that the game computes exactly the same match on your PC
as on mine, which online play with rollback needs.

1. Unzip this folder anywhere.
2. Double-click Verification.bat.
   The game opens and replays a recorded match by itself, twice (a few minutes; it may look
   faster than normal). Do not touch anything while it runs. It closes by itself.
3. At the end the window shows VERDICT OK or VERDICT NOT OK.
4. Send me back the file RESULT.txt from this folder (either way).

Nothing is installed and nothing is written outside this folder.
The disc image and the game files are for this test only: please do not share them.
"""


def link_or_copy(src, dst):
    try:
        os.link(src, dst)
    except OSError:
        shutil.copy2(src, dst)


def package(game, out):
    record = os.path.join(game, 'enregistrement.txt')
    journal = os.path.join(game, 'enregistrement_journal.txt')
    if not os.path.exists(record) or not os.path.exists(journal):
        sys.exit('pas de partie enregistrée (Enregistrer.bat : enregistrement.txt et enregistrement_journal.txt)')
    hashes = state_hashes(journal)
    if not hashes:
        sys.exit("enregistrement_journal.txt n'a pas d'empreintes ([state] hash)")
    frames = 0
    with open(journal, encoding='utf-8', errors='replace') as f:
        for line in f:
            m = re.search(r'\[window\] (\d+) game frames in', line)
            if m:
                frames = int(m.group(1))
    quit_after = max(frames, max(hashes)) + 3
    card = card_folder(game)
    if not card:
        sys.exit('carte mémoire introuvable dans le préfixe')
    if os.path.exists(out):
        shutil.rmtree(out)
    os.makedirs(os.path.join(out, 'packs'))
    for name in ('sc3.exe', 'SCES_533.12', 'disc.iso', 'sc3_symbols.txt'):  # the symbol map: the game stops without it
        link_or_copy(os.path.join(game, name), os.path.join(out, name))
    for name in sorted(os.listdir(os.path.join(game, 'packs'))):
        link_or_copy(os.path.join(game, 'packs', name), os.path.join(out, 'packs', name))
    shutil.copy2(record, os.path.join(out, 'replay.txt'))
    shutil.copytree(card, os.path.join(out, 'card'))
    with open(os.path.join(out, 'reference.txt'), 'w', encoding='ascii', newline='\n') as ref:
        ref.write('sc3_determinism_reference\n')
        for name in ('sc3.exe', 'SCES_533.12', 'disc.iso', 'replay.txt'):
            print(f'empreinte de {name}…', flush=True)
            ref.write(f'sha256 {name} {sha256(os.path.join(out, name))}\n')
        ref.write(f'frames {quit_after}\n')
        for frame in sorted(hashes):
            ref.write(f'state {frame} {hashes[frame]}\n')
    with open(os.path.join(out, 'Verification.bat'), 'w', newline='\r\n', encoding='ascii') as f:
        f.write(TEST_BAT.replace('QUIT', str(quit_after)))
    with open(os.path.join(out, 'verify.ps1'), 'w', newline='\r\n', encoding='ascii') as f:
        f.write(VERIFY_PS1)
    with open(os.path.join(out, 'README.txt'), 'w', newline='\r\n', encoding='ascii') as f:
        f.write(TEST_README)
    size = sum(os.path.getsize(os.path.join(r, n)) for r, _, ns in os.walk(out) for n in ns)
    print(f'dossier de test : {out} ({size / 1e9:.1f} Go, {len(hashes)} empreintes, partie de {quit_after} images)')
    print('À compresser et envoyer tel quel. Contrôle possible ici : lancer Verification.bat dans ce dossier.')


def main():
    if len(sys.argv) == 4 and sys.argv[1] == 'package':
        package(sys.argv[2], sys.argv[3])
        return
    if len(sys.argv) != 3 or sys.argv[1] not in ('prepare', 'check'):
        sys.exit(__doc__)
    if sys.argv[1] == 'prepare':
        prepare(sys.argv[2])
    else:
        sys.exit(check(sys.argv[2]))


if __name__ == '__main__':
    main()
