#!/usr/bin/env python3
"""Soulcalibur III (port): the game's own input lag, measured on the frozen match (Record.bat).

How: the match replayed once as recorded (the baseline), then once per probe with one extra button press added at a
frame where player 1 holds nothing. Deterministic runs give the same pictures until the extra press changes something:
the first frame whose picture differs from the baseline's, minus the frame that reads the press (the script's frame
N is read by the (N+1)th frame, whose picture is frame_{N+1}), is the game's own lag in frames (0: the press shows in the picture of the very frame that read it). The PC's own delays (the pad's
read, the window, the screen) come on top: [latency] press to picture measures those.

  sc3_input_lag.py prepare <frozen folder>   probes in <frozen>/input_lag (probe_N.txt, probes.txt)
  sc3_input_lag.py compare <bench folder>    reads <bench>/input_lag_captures/{baseline,probe_N}, writes the result

InputLag.bat runs the game for the baseline and the probes between the two.
"""
import os
import sys

BUTTON = "SQUARE"  # an attack button (the game's horizontal attack with the default buttons)
HOLD = 4           # frames held
IDLE_BEFORE = 6    # frames with nothing held before the press
IDLE_AFTER = 12    # and after it (a quiet window: what changes is the press's doing)
WINDOW = (-1, 10)  # the frames captured around each press
PROBES = 6


def read_replay(path):
    events = []
    text = open(path, encoding="ascii").read().strip()
    for item in filter(None, text.split(",")):
        frame, rest = item.split(":")
        button, length = rest.split("/")
        events.append((int(frame), button, int(length)))
    return text, events


def fight_start(frozen):
    """The fight's first frame (scene 0x8) in the recording's log, or 0."""
    for log in (os.path.join(frozen, "log.txt"), os.path.join(frozen, "..", "fight_1.txt")):
        if os.path.exists(log):
            for line in open(log, encoding="utf-8", errors="replace"):
                # "[sc3:scene] frame N scene 0x8" (then " ended M" since 12/12)
                if line.startswith("[sc3:scene] frame ") and line.split()[3:5] == ["scene", "0x8"]:
                    return int(line.split()[2])
    return 0


def prepare(frozen):
    text, events = read_replay(os.path.join(frozen, "replay.txt"))
    busy = set()
    for frame, _, length in events:
        busy.update(range(frame, frame + length))
    last = max(f + n for f, _, n in events)
    start = max(fight_start(frozen), 0) + 300  # past the fight's introduction
    probes, frame = [], start
    while frame < last - 200 and len(probes) < PROBES:
        quiet = all(f not in busy for f in range(frame - IDLE_BEFORE, frame + HOLD + IDLE_AFTER))
        if quiet:
            probes.append(frame)
            frame += 400  # spread over the match
        else:
            frame += 1
    out = os.path.join(frozen, "input_lag")
    os.makedirs(out, exist_ok=True)
    for i, frame in enumerate(probes, 1):
        with open(os.path.join(out, f"probe_{i}.txt"), "w", encoding="ascii") as f:
            f.write(f"{text},{frame}:{BUTTON}/{HOLD}")
    with open(os.path.join(out, "probes.txt"), "w", encoding="ascii") as f:
        for i, frame in enumerate(probes, 1):
            frames = ",".join(str(frame + d) for d in range(WINDOW[0], WINDOW[1] + 1))
            f.write(f"{i} {frame} {frame + WINDOW[1] + 2} {frames}\n")
        f.write("baseline " + ",".join(str(p + d) for p in probes for d in range(WINDOW[0], WINDOW[1] + 1)) + "\n")
    print(f"{len(probes)} probes ({BUTTON} held {HOLD} frames) at frames {', '.join(map(str, probes))}")


THRESHOLD = 24  # a pixel counts as changed past this (0-255): the runs' pictures carry a faint noise (seen 10/12)


def same(a, b):
    """True when no pixel differs past THRESHOLD, None when a capture is missing."""
    if not (os.path.exists(a) and os.path.exists(b)):
        return None
    from PIL import Image  # pip install pillow
    import numpy as np
    x = np.asarray(Image.open(a).convert("RGB"), dtype=np.int16)
    y = np.asarray(Image.open(b).convert("RGB"), dtype=np.int16)
    return not (np.abs(x - y).max(axis=2) > THRESHOLD).any()


def compare(bench):
    probes_file = os.path.join(bench, "frozen", "input_lag", "probes.txt")
    captures = os.path.join(bench, "input_lag_captures")
    lines = [l.split() for l in open(probes_file, encoding="ascii") if not l.startswith("baseline")]
    results, report = [], []
    for number, frame, _, _ in lines:
        frame = int(frame)
        first = None
        for f in range(frame + WINDOW[0], frame + WINDOW[1] + 1):
            name = f"frame_{f:06d}.png"
            s = same(os.path.join(captures, "baseline", name), os.path.join(captures, f"probe_{number}", name))
            if s is None:
                report.append(f"probe {number} (frame {frame}): capture {name} missing")
                first = "missing"
                break
            if not s:
                first = f
                break
        if first is None:
            report.append(f"probe {number} (press at script frame {frame}): no change within {WINDOW[1]} frames "
                          "(the character could not act then: not counted)")
        elif first != "missing":
            # The script's frame N is applied while N frames have ended: the frame that reads it is the (N+1)th, and
            # its picture is frame_{N+1}.png. 0: the press shows in the picture of the frame that read it.
            lag = first - (frame + 1)
            results.append(lag)
            note = " (before the press: the runs differ, the measure is not valid)" if lag < 0 else ""
            report.append(f"probe {number} (press at script frame {frame}, read by frame {frame + 1}): first different picture at frame {first}: "
                          f"{lag} frame(s) of the game's own{note}")
    valid = [r for r in results if r >= 0]
    if valid:
        report.append(f"input lag of the game itself: {min(valid)} frame(s) at best, {max(valid)} at worst "
                      f"({len(valid)} probes; 0 = shown in the frame that read the press; ~16.7 ms a frame)")
    text = "\n".join(report)
    print(text)
    with open(os.path.join(bench, "input_lag_result.txt"), "w", encoding="utf-8") as f:
        f.write(text + "\n")


if __name__ == "__main__":
    if len(sys.argv) != 3 or sys.argv[1] not in ("prepare", "compare"):
        print(__doc__)
        sys.exit(1)
    (prepare if sys.argv[1] == "prepare" else compare)(sys.argv[2])
