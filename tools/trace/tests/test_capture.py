import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "trace"))
import trace_ppsspp as tp


class StringCaptureTests(unittest.TestCase):
    def test_log_format_adds_string_field_only_for_string_args(self):
        fmt = tp.stub_log_format("sceKernelCreateThread", {"sceKernelCreateThread": [0]})
        self.assertIn("{a0:s}", fmt)
        self.assertEqual(fmt,
                         "S {threadid} {usec} {ra} {a0} {a1} {a2} {a3}\x1e{a0:s}")
        self.assertEqual(tp.stub_log_format("sceKernelLockMutex", {"sceIoRename": [0, 1]}),
                         "S {threadid} {usec} {ra} {a0} {a1} {a2} {a3}")

    def test_parse_entry_keeps_entry_time_string_with_spaces(self):
        payload = "0x113 0x44 0x08b2e620 0x09fff550 0 0 0\x1ePDI: build name"
        tid, usec, ra, args, strs = tp.parse_stub_entry(payload, [0])
        self.assertEqual((tid, usec, ra), (0x113, 0x44, 0x08b2e620))
        self.assertEqual(args, [0x09fff550, 0, 0, 0])
        self.assertEqual(strs, {"0": "PDI: build name"})

    def test_parse_entry_two_strings(self):
        payload = "0x1 0x2 0x3 0x09fff000 0x09fff100 0 0\x1ea\x1eb"
        tid, usec, ra, args, strs = tp.parse_stub_entry(payload, [0, 1])
        self.assertEqual(strs, {"0": "a", "1": "b"})

    def test_finalize_does_not_read_stale_end_ram(self):
        addr = 0x09fff550
        ram = bytearray(tp.USER_RAM_SIZE)
        off = addr - tp.USER_RAM
        ram[off:off + 1] = b"."
        call = {
            "type": "call", "thread": 0x113, "lib": "ThreadManForUser",
            "nid": "0x446d8de6", "name": "sceKernelCreateThread",
            "args": [addr, 0, 0x40, 0x10000], "ret": 0x174,
            "strs": {"0": "PDI:00000001"},
        }
        out = tp.finalize([call], bytes(ram), {0x113: "root"}, {"sceKernelCreateThread": [0]})
        self.assertEqual(out[0]["strs"], {"0": "PDI:00000001"})
        self.assertEqual(out[0]["thread_name"], "root")

    def test_stop_condition_matches_v0_only(self):
        self.assertTrue(tp.stop_condition_matches("v0 == 0x276", 0x276))
        self.assertFalse(tp.stop_condition_matches("v0 == 0x276", 0x40))
        self.assertFalse(tp.stop_condition_matches("v0 != 0x276", 0x40))

    def test_parse_entry_skips_null_and_unmapped_addresses(self):
        payload = "0x1 0x2 0x3 0x0 0x00100000 0 0\x1etoo late\x1eother"
        tid, usec, ra, args, strs = tp.parse_stub_entry(payload, [0, 1])
        self.assertEqual(strs, {})


if __name__ == "__main__":
    unittest.main()
