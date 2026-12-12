import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from power_report import incremental, summarize


def sample(seq, qh, task=1, **fields):
    row = dict(Seq=seq, UptimeMs=seq * 60000, QH=qh, USB="0", Charging="0",
               Trigger="periodic", Dropped=0, Tasks=1, Task=task, Name="test",
               Role="S", AppID="AA", Dispatches=2, CyclesHi=0, CyclesLo=50)
    return dict(row, **fields)


class ReportTest(unittest.TestCase):
    def test_duration_normalized_comparison(self):
        on = summarize([sample(0, 10), sample(1, 9), sample(2, 8)])
        off = summarize([sample(0, 10), sample(1, 9.5, Role="K")])
        self.assertEqual(incremental(on, off, "AA"), 1)
        with self.assertRaises(ValueError):
            incremental(on, on, "AA")

    def test_app_rollup_and_processes(self):
        rows = [sample(0, 12), sample(1, 11.5, Tasks=2, CyclesHi=1),
                sample(1, 11.5, 2, Tasks=2, Role="G")]
        cycles, runs, elapsed, loss, skipped = summarize(rows)
        self.assertEqual(cycles, {"AA": (1 << 32) + 100})
        self.assertEqual((runs["AA"], elapsed, loss, skipped), (4, 60000, 0.5, 0))
        self.assertEqual(len(summarize(rows, True)[0]), 2)

    def test_exclusions(self):
        rows = [sample(0, 12), sample(1, 11, USB="1"), sample(2, 10),
                sample(4, 9), sample(5, 8, Dropped=1), sample(6, 7, Tasks=2),
                sample(7, 8), sample(8, 7, Role="K")]
        cycles, _, elapsed, loss, skipped = summarize(rows)
        self.assertEqual(cycles, {"test #1": 50})
        self.assertEqual((elapsed, loss, skipped), (60000, 1, 4))


if __name__ == "__main__":
    unittest.main()
