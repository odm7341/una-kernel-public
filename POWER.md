# UNA Watch v1.7.0 power profiler

Experimental firmware. Built from `v1.7.0` (`114fe126`). The report runs on
a computer with Python 3.9+. Hardware behavior and profiler overhead need
validation. Back up your watch and have the official 1.7.0 OTA available.
Follow the [bootloader instructions](README.md#installing-on-the-watch)
with **only the profiler `.ota`**. Leave the factory `.gld` in place.
Use the official OTA the same way to revert.

## Record

On the normal watch USB drive, back up `debug_settings.json` and merge
this field at the root, preserving existing settings:

```json
{"battCfg":{"logEnable":true,"period":60}}
```

Eject, unplug and reboot. Give it at least two minutes. Confirm that
`Log/Battery/profile_*.csv` appears, and that launching a known app produces
its ID (compare `Apps/app_list.json`). The existing battery logger drives
the snapshots. Logging costs power and flash writes. Restore your settings
or set `logEnable` false and reboot after diagnosis. Logs contain task names,
app IDs, and device identifiers in filenames; keep them private.

## Analyze

Copy profile CSVs to your computer. Use one recording per invocation; pass
rollover segments from that recording in order. Each prefix retains ten
segments of approximately 1 MiB. Copy logs before they roll away.

```sh
python3 power_report.py profile_example.csv
python3 power_report.py --processes profile_example.csv
python3 power_report.py --compare 4BD39DEF129AAF81 off.csv on.csv
```

The first report groups GUI and service tasks by 64-bit app ID. The second
splits tasks by creation number (G = GUI, S = service, K = kernel/unmapped).
Names are limited to 15 characters. Dispatches count times scheduled, not
physical wakeups. CPU share is the fraction of recorded cycles, **not battery
percentage**. Interrupts can count against the interrupted task, and shared
kernel workers, display, radios and sensors are not assigned to their callers.
The 32-bit DWT counter measures modulo 2^32 per slice; long uninterrupted
slices, counter resets and clock changes can distort results. Up to 32
simultaneous app task mappings and 64 distinct tasks per interval are tracked.
Unmapped tasks remain separate. The logger's work is also visible.

For a suspect app, make matched **off** and **on** recordings with logging
enabled in both. Keep other apps, phone, GPS use, screen and conditions alike.
Use several hours per run (QH resolution 0.5 mAh), then repeat in reverse
order. Replace the example ID with the suspect's ID. `--compare` subtracts
the off-run discharge rate scaled to the on-run duration, and checks the
app appeared only in the on run. This estimates the change in whole-watch
drain including indirect costs. Other changes can confound the result.
Intervals with USB, charging, missing snapshots, task overflow, or implausible
counter jumps are excluded. Measurements use the MAX17262 QH counter.

Optional `--mah-per-gcycle VALUE` multiplies cycles by an independently
calibrated incremental CPU cost. Derive it from additional charge divided by
additional gigacycles in equal-duration CPU-only load vs idle trials at the
same clock. Leave unset without calibration. It excludes peripheral costs.
