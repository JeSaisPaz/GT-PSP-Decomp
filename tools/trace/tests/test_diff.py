import json, sys, unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "trace"))
import diff_trace as dt


def call(lib="L", nid="0x1", name="f", args=None, thread=0, tname=None, ret=0, strs=None):
    return {"lib": lib, "nid": nid, "name": name, "args": args or [0, 0, 0, 0],
            "thread": thread, "thread_name": tname, "ret": ret, "t_us": 0, "strs": strs or {}}


class DiffTests(unittest.TestCase):
    def cfg(self):
        return dt.load_config(None)

    def test_match_thread_ordinal_and_argc(self):
        cfg = self.cfg()
        a = [call(nid="0x2", name="sceIoOpen", args=[0x111, 0, 0, 0xdeadbeef], thread=0x113),
             call(nid="0x3", name="sceKernelCpuSuspendIntr", args=[1, 2, 3, 4], thread=0x114)]
        b = [call(nid="0x2", name="sceIoOpen", args=[0x111, 0, 0, 0], thread=0),
             call(nid="0x3", name="sceKernelCpuSuspendIntr", args=[1, 2, 3, 9], thread=1)]
        dt.annotate_threads(a, "ordinal")
        dt.annotate_threads(b, "ordinal")
        self.assertIsNone(dt.compare_calls(a, b, cfg))

    def test_string_arg_compares_content(self):
        cfg = self.cfg()
        a = [call(nid="0x4", name="sceIoOpen", args=[0x1000, 1, 0, 0], strs={"0": "disc0:/GT.VOL"})]
        b = [call(nid="0x4", name="sceIoOpen", args=[0x2000, 1, 0, 0], strs={"0": "disc0:/GT.VOL"})]
        self.assertIsNone(dt.compare_calls(a, b, cfg))

    def test_ignore_calls_drops_timing(self):
        cfg = self.cfg()
        a = [call(name="a"), call(name="sceDisplayWaitVblankStart"), call(name="b")]
        b = [call(name="a"), call(name="b")]
        fa, ma = dt.filter_calls(a, cfg)
        fb, mb = dt.filter_calls(b, cfg)
        self.assertEqual((len(fa), ma, len(fb), mb), (2, 1, 2, 0))
        dt.annotate_threads(fa, cfg["thread_mode"])
        dt.annotate_threads(fb, cfg["thread_mode"])
        self.assertIsNone(dt.compare_calls(fa, fb, cfg))

    def test_first_divergence(self):
        cfg = self.cfg()
        a = [call(name="a"), call(name="x", args=[1, 0, 0, 0]), call(name="b")]
        b = [call(name="a"), call(name="x", args=[2, 0, 0, 0]), call(name="b")]
        div = dt.compare_calls(a, b, cfg)
        self.assertEqual(div["index"], 1)
        self.assertEqual(div["kind"], "mismatch")

    def test_state_hash_mismatch_and_ignore(self):
        cfg = self.cfg()
        a = {"entry": {"name": "entry", "hashes": {"ram_hash": "aa", "data_hash": "bb"}}}
        b = {"entry": {"name": "entry", "hashes": {"ram_hash": "aa", "data_hash": "cc"}}}
        div = dt.compare_states(a, b, cfg)
        self.assertEqual(div["hash"], "data_hash")
        self.assertIsNone(dt.compare_states(a, b, cfg, ignore_hashes=True))

    def test_uid_mapping_typed_creation_ordinal(self):
        cfg = self.cfg()
        a = [call(lib="M", nid="0x10", name="sceKernelGetModuleIdByAddress", ret=0x112, thread=0x113),
             call(lib="M", nid="0x11", name="sceKernelCreateMutex", ret=0x11c, thread=0x114),
             call(lib="T", nid="0x12", name="sceKernelLockMutex", args=[0x11c, 1, 0, 0], thread=0x114)]
        b = [call(lib="M", nid="0x10", name="sceKernelGetModuleIdByAddress", ret=1, thread=0),
             call(lib="M", nid="0x11", name="sceKernelCreateMutex", ret=0x200, thread=1),
             call(lib="T", nid="0x12", name="sceKernelLockMutex", args=[0x200, 1, 0, 0], thread=1)]
        dt.annotate_threads(a, "ordinal")
        dt.annotate_threads(b, "ordinal")
        dt.map_uids(a)
        dt.map_uids(b)
        self.assertEqual(a[0]["_uid_ret"], "module:0")
        self.assertEqual(b[0]["_uid_ret"], "module:0")
        self.assertEqual(a[2]["_uid_args"][0], "mutex:0")
        self.assertIsNone(dt.compare_calls(a, b, cfg))
        self.assertIsNone(dt.compare_returns(a, b, 3, cfg))

    def _per_thread(self, calls):
        dt.annotate_threads(calls, "per_thread")
        kept, _ = dt.filter_calls(calls, self.cfg())
        dt.map_uids(kept, per_thread=True)
        return kept

    def test_per_thread_ignores_cross_thread_interleaving(self):
        cfg = self.cfg()
        a = [call(name="a", thread=1, tname="A"), call(name="b", thread=2, tname="B"),
             call(name="c", thread=1, tname="A")]
        b = [call(name="b", thread=1, tname="B"), call(name="a", thread=2, tname="A"),
             call(name="c", thread=2, tname="A")]
        self.assertIsNone(dt.compare_per_thread(self._per_thread(a), self._per_thread(b), cfg))

    def test_per_thread_checks_each_thread_sequence(self):
        cfg = self.cfg()
        a = [call(name="a", thread=1, tname="A", args=[1, 0, 0, 0]),
             call(name="b", thread=2, tname="B")]
        b = [call(name="a", thread=1, tname="A", args=[2, 0, 0, 0]),
             call(name="b", thread=2, tname="B")]
        div = dt.compare_per_thread(self._per_thread(a), self._per_thread(b), cfg)
        self.assertEqual((div["kind"], div["thread"], div["index"]), ("thread_call", "A", 0))

    def test_per_thread_return_mismatch(self):
        cfg = self.cfg()
        a = [call(name="a", thread=1, tname="A", ret=1)]
        b = [call(name="a", thread=1, tname="A", ret=0)]
        div = dt.compare_per_thread(self._per_thread(a), self._per_thread(b), cfg)
        self.assertEqual((div["kind"], div["ref_ret"], div["got_ret"]), ("thread_return", 1, 0))

    def test_per_thread_checks_cross_thread_sync_order(self):
        cfg = self.cfg()
        a = [call(name="sceKernelLockMutex", thread=1, tname="A"),
             call(name="sceKernelSignalSema", thread=2, tname="B")]
        b = [call(name="sceKernelSignalSema", thread=1, tname="B"),
             call(name="sceKernelLockMutex", thread=2, tname="A")]
        div = dt.compare_per_thread(self._per_thread(a), self._per_thread(b), cfg)
        self.assertEqual((div["kind"], div["index"]), ("sync_order", 0))

    def test_per_nid_arity_mask(self):
        cfg = dict(self.cfg())
        cfg["argc"] = dict(cfg["argc"])
        cfg["argc"]["0x77"] = 1
        a = [call(nid="0x77", name="x", args=[1, 5, 0, 0])]
        b = [call(nid="0x77", name="x", args=[1, 9, 0, 0])]
        dt.annotate_threads(a, "ordinal")
        dt.annotate_threads(b, "ordinal")
        dt.map_uids(a)
        dt.map_uids(b)
        self.assertIsNone(dt.compare_calls(a, b, cfg))


if __name__ == "__main__":
    unittest.main()
