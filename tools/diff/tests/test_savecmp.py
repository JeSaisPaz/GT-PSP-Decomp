#!/usr/bin/env python3
"""savecmp excuses only leftover bytes the native build zeroes: unused gear slots and garage event padding."""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import savecmp  # noqa: E402

GEAR_AT, CALENDAR_AT = 40, 100
GARAGE, RACE = CALENDAR_AT + 8, CALENDAR_AT + 8 + savecmp.EVENT_SIZE


def save():
    a = bytearray(400 + 2 * savecmp.EVENT_SIZE)
    a[GEAR_AT - 16 : GEAR_AT] = b"\xff" * 16
    struct.pack_into("<7H", a, GEAR_AT, 3077, 3362, 2225, 1607, 1219, 971, 812)
    struct.pack_into("<II", a, CALENDAR_AT, 0x25778C, 2)
    struct.pack_into("<IB", a, GARAGE, 0x25778C, 1)
    struct.pack_into("<IB", a, RACE, 0x25778C, 2)
    return a


class SaveCompare(unittest.TestCase):
    def excused(self, offset):
        native = save()
        recomp = bytearray(native)
        recomp[offset] = native[offset] ^ 0x5A
        _, rest = savecmp.compare_payloads(bytes(native), bytes(recomp))
        return not rest

    def test_leftovers_are_excused(self):
        for offset in (GEAR_AT + 14, GEAR_AT + 23, GARAGE + 6, GARAGE + 0x0F):
            self.assertTrue(self.excused(offset), offset)

    def test_data_is_not(self):
        # a used gear, the byte after the gear list, the event's type and value, a race event's +6
        for offset in (GEAR_AT + 12, GEAR_AT + 24, GARAGE + 4, GARAGE + 8, RACE + 6, 5):
            self.assertFalse(self.excused(offset), offset)

    def test_native_byte_must_be_zero(self):
        native = save()
        native[GARAGE + 6] = 1
        _, rest = savecmp.compare_payloads(bytes(native), bytes(save()))
        self.assertEqual(rest, [GARAGE + 6])


if __name__ == "__main__":
    unittest.main()
