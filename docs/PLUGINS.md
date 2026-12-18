# Plugins

A plugin is a native library that the game loads at start-up: a `.dll` on Windows, a `.so` on Linux. It can read the
game's memory, take over one of the game's functions, receive the text the game draws, and observe the engine's own
keys, the settings window and the pads. Soulcalibur III Access, which reads the game aloud through a screen reader, is
the plugin this interface was made for (#135).

A plugin needs no change to the game's source and no BozoEngine header: only
[`bozo/port/sc3_plugin.h`](../bozo/port/sc3_plugin.h), plain C. [`examples/plugin/`](../examples/plugin/) has a
complete one.

## Installing one

Put the library in a `plugins` folder next to the game's executable (`game/plugins/` in the release folder). The game
loads every `.dll` (Windows) or `.so` (Linux) there in name order, and the log says, for each, whether it started:

```
[sc3:plugin] sc3_access.dll: started
```

Builds and updates never touch `game/plugins/`. Set `SC3_NO_PLUGINS=1` to start without any. Plugins are never loaded
in deterministic runs (`PS2X_DETERMINISTIC=1`, the determinism test), in runs driven by `--pad-script`, or by
`sc3-headless`.

## Writing one

Export one function:

```c
#include "sc3_plugin.h"

SC3_PLUGIN_EXPORT int sc3_plugin_start(const sc3_host *host)
{
    if (host->abi < SC3_PLUGIN_ABI)
        return 1;          /* an older game: stay unloaded */
    host->on_text(my_text, NULL);
    return 0;
}
```

It is called once, after the port's own overrides are installed and before the game runs. Register everything there:
`wrap` and the `on_*` calls do nothing after it returns. What it registered is kept only if it returns 0; any other
value drops its wraps and listeners. Declare it with the header's `sc3_plugin_start` declaration in scope (or
`extern "C"` in C++), so its name is exported unmangled. `host` stays valid for the whole run. Later versions of the
interface only add fields at the end of `sc3_host`; check `host->abi` (or `host->size`) before using a newer one.

Build it with the same compiler family as the game: on Windows the build kit's MinGW
(`gcc -std=c99 -shared -I bozo/port my_plugin.c -o my_plugin.dll`), on Linux `cc -shared -fPIC`.

## What it gets

| Entry | Thread | What for |
| --- | --- | --- |
| `memory()`, `memory_size` | any | The game's 32 MB of memory. Null until the game first runs, then the same pointer for the whole run. |
| `log(line)` | any | A line in the game's log, after `[sc3:plugin] `. |
| `wrap(address, wrapper, user)` | start only | Every call of the game's function at `address` reaches `wrapper`. Only for the functions the port already overrides (the build's `build/sc3_gen/sc3_overrides.txt` lists them, among them the text renderer, the picture labels and `FrameKick`): the game's code calls every other function directly. Up to 64 wraps. |
| `call_original(call)` | game | From a wrapper (it does nothing on a frame listener's call): runs what was at the address before (the port's override or the game's code). A wrapper that never calls it returns to the caller with no result set. |
| `reg`, `set_reg`, `freg`, `set_freg` | game | The calling thread's registers (a0-a3 are 4-7, v0 is 2, sp 29, ra 31; floats f0-f31). |
| `call_game(call, address, args, count, result)` | game | Runs one of the game's functions to its return with up to four arguments, from a wrapper or a frame listener (to play the game's own menu sounds, for instance). The caller's registers come back unchanged. |
| `on_text` | game | Each piece of text the game draws, formatted (markup applied, `%s` filled in), in the disc's own encoding, with where it goes on the 640 x 448 screen. Measuring passes are not reported. |
| `on_frame` | game | Each frame the game hands to the renderer: the place for `call_game`. |
| `on_event` | window (a `notice` from whichever thread showed it, often the game's) | What the engine's keys and windows did: `notice` (each line the window shows, such as `Slot 3: empty`), `settings` (`open` / `closed`), `overlay` (F3), `window` (the window mode), `speed`, `pause`, `frame-advance`, `capture`, `screenshot`. Ignore kinds you do not know. |
| `on_focus` | window | The settings window's (F2) control with the keyboard or controller focus: its section, heading, label, value, the focused part (`switch`, `choice`, `previous`, `next`, `button`, `key`, `slider`...) and description. Called when the focused control or its value changes. |
| `on_pad` | window | Each player's pad before the game reads it, which the filter may change: a mod's own buttons can be kept from the game. |

The game's thread and the window's thread run at the same time: lock what a game-thread callback and a window-thread
callback share. Strings and structures handed to a callback are valid only during that call, and only the `sc3_call`
the host handed a callback may be passed back to it.

## Keeping source changes through updates

A mod that still adds files to the source folder lists them in `release_files.local.txt` at the source folder's top,
one path per line (a folder ends with `/`, `#` starts a comment). `sc3_build.py` removes the files a newer release no
longer has, but keeps the ones listed there.
