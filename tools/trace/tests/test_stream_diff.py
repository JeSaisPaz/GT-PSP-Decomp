import json, sys, tempfile, unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "trace"))
import diff_trace as dt
import stream_diff as sd


def rec(seq, name, ret=0, args=None, tname="t"):
    return {"type": "call", "seq": seq, "t_us": seq, "thread": 1, "thread_name": tname,
            "lib": "L", "nid": "0x%08x" % (seq + 1), "name": name,
            "args": args or [0, 0, 0, 0], "strs": {}, "ret": ret}


def write(path, calls):
    with open(path, "w", encoding="utf-8") as f:
        f.write('{"type":"header","format":"gt-hle-trace","version":1}\n')
        for c in calls:
            f.write(json.dumps(c) + "\n")


class StreamDiffTests(unittest.TestCase):
    def run_diff(self, ref, got, **kw):
        with tempfile.TemporaryDirectory() as d:
            rp, gp = Path(d) / "ref.jsonl", Path(d) / "got.jsonl"
            write(rp, ref)
            write(gp, got)
            cfg = dt.load_config(None)
            return sd.compare(str(rp), str(gp), cfg, 2, 100, **kw)

    def test_match(self):
        calls = [rec(0, "a", ret=1), rec(1, "b", ret=2)]
        self.assertEqual(self.run_diff(calls, calls), 0)

    def test_return_divergence_and_ignore(self):
        ref = [rec(0, "a", ret=0xffffffff)]
        got = [rec(0, "a", ret=0)]
        self.assertEqual(self.run_diff(ref, got), 1)
        self.assertEqual(self.run_diff(ref, got, extra_ignore_ret=["a"]), 0)

    def test_extra_call_divergence(self):
        ref = [rec(0, "a"), rec(1, "b"), rec(2, "c")]
        got = [rec(0, "a"), rec(1, "c")]
        self.assertEqual(self.run_diff(ref, got), 1)

    def test_shorter_got_trace_is_not_divergence(self):
        ref = [rec(0, "a"), rec(1, "b")]
        got = [rec(0, "a")]
        self.assertEqual(self.run_diff(ref, got), 0)

    def test_arg_divergence(self):
        ref = [rec(0, "a", args=[1, 0, 0, 0])]
        got = [rec(0, "a", args=[2, 0, 0, 0])]
        self.assertEqual(self.run_diff(ref, got), 1)


if __name__ == "__main__":
    unittest.main()
