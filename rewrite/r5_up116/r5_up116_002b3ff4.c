/* GT PSP EBOOT 0x002b3ff4 - find database entry matching name and checksum */
#include "r5_up116.h"

u32 r5_up116_002b3ff4(R5Up116_Db *value, const u8 *extra, const u8 *data, u32 length)
{
  u8 frame_70[64];
  s32 i;
  u32 hash;
  u32 id;
  u32 swapped;
  if (value->count > 0)
  {
    for (i = 0; i < value->count; i++)
    {
      if (up116_callee_00331fd8(value->entries[i].name, extra) == 0)
      {
        up116_callee_00325930(frame_70, value->entries[i].words, 0x20);
        up116_callee_00325798(frame_70, data, length);
        hash = up116_callee_00325e88(0, data, length);
        id = value->entries[i].id;
        swapped = (id << 0x18) | (((id >> 8) & 0xff) << 0x10) |
                  (((id >> 0x10) & 0xff) << 8) | (id >> 0x18);
        if (hash == swapped)
        {
          return 1;
        }
        up116_callee_00325798(frame_70, data, length);
        return 0;
      }
    }
  }
  return 1;
}
