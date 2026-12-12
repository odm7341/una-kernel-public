"""Summarize a UNA profiler session (pass rollover segments in order)."""
import argparse
import csv
from collections import Counter
from itertools import groupby
import math


def read(paths):
    for path in paths:
        with open(path, newline="") as f:
            yield from csv.DictReader(f)


def summarize(rows, processes=False, names=None):
    cycles, dispatches = Counter(), Counter()
    previous = None
    skipped = elapsed = 0
    charge = 0.0
    for key, group in groupby(rows, lambda r: r["Seq"]):
        batch = list(group)
        first = batch[0]
        seq, ms, qh = int(key), int(first["UptimeMs"]), float(first["QH"])
        if not math.isfinite(qh):
            raise ValueError("invalid charge counter")
        last = previous
        previous = (seq, ms, qh) if first["USB"] == first["Charging"] == "0" else None
        if not last or not previous or first["Trigger"] not in ("periodic", "shutdown"):
            continue
        dt = (ms - last[1]) % 2**32
        loss = last[2] - qh
        if (seq != last[0] + 1 or not 0 < dt <= 3600000 or
                not 0 <= loss <= 200 * dt / 3600000 + 1 or
                int(first["Dropped"]) or len(batch) != int(first["Tasks"]) or
                len({r["Task"] for r in batch}) != len(batch)):
            skipped += 1
            continue
        elapsed += dt
        charge += loss
        for r in batch:
            label = f'{r["Name"]} #{r["Task"]}'
            if r["Role"] in ("G", "S"):
                if names is not None:
                    names[r["AppID"]] = r["Name"].removesuffix(".SRV").removesuffix(".GUI")
                label = r["AppID"] + (f' {r["Role"]} {label}' if processes else "")
            cycles[label] += (int(r["CyclesHi"]) << 32) + int(r["CyclesLo"])
            dispatches[label] += int(r["Dispatches"])
    return cycles, dispatches, elapsed, charge, skipped


def incremental(target, baseline, app):
    """Compare two matched recordings, requiring the target app only in one."""
    if app not in target[0] or app in baseline[0] or not baseline[2] or not target[2]:
        raise ValueError("need target app active in test and absent in a complete baseline")
    return target[3] - baseline[3] * target[2] / baseline[2]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("segments", nargs="+")
    parser.add_argument("--processes", action="store_true")
    parser.add_argument("--compare", nargs=2, metavar=("APPID", "BASELINE_CSV"),
                        help="estimate incremental drain vs a matched app-off run")
    parser.add_argument("--mah-per-gcycle", type=float, help="calibrated incremental CPU cost")
    args = parser.parse_args()
    rate = args.mah_per_gcycle
    if rate is not None and not (math.isfinite(rate) and rate > 0):
        parser.error("calibration must be finite and positive")
    try:
        names = {}
        result = summarize(read(args.segments), args.processes, names)
        cycles, dispatches, elapsed, charge, skipped = result
        if args.compare:
            if args.processes:
                parser.error("--compare requires app grouping")
            app, baseline = args.compare
            delta = incremental(result, summarize(read([baseline])), app.upper())
            print(f"{app} on vs off: {delta:+.3f} mAh ({delta * 3600000 / elapsed:+.3f} mAh/h)"
                  " whole-watch difference; other changes can affect this")
    except (KeyError, ValueError, TypeError, csv.Error) as exc:
        parser.error(f"invalid or truncated profile: {exc}")
    total = sum(cycles.values())
    if not total:
        parser.error("no complete unplugged intervals with cycles")
    print(f"Watch discharge: {charge:.3f} mAh over {elapsed / 60000:.1f} min; "
          f"{skipped} suspect intervals excluded")
    print("   Cycles %    Dispatches    Gcycles    Est CPU mAh    App ID / task")
    for label, count in cycles.most_common():
        cost = f"{rate * count / 1e9:.5f}" if rate else "uncalibrated"
        print(f"{100 * count / total:10.2f} {dispatches[label]:13} {count / 1e9:10.5f} "
              f"{cost:>14}    {label} {names.get(label, '')}")


if __name__ == "__main__":
    main()
