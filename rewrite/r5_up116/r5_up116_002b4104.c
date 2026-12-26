/* GT PSP EBOOT 0x002b4104 - insert or replace database entry with 32-byte payload */
#include "r5_up116.h"

u32 r5_up116_002b4104(R5Up116_Db *value, const u8 *extra, const R5Up116_Source *source, const u32 *fourth)
{
  s32 count;
  s32 i;
  s32 slot;
  u32 k;
  count = value->count;
  if (count < 0x20)
  {
    for (i = 0; i < count; i++)
    {
      if (up116_callee_00331fd8(value->entries[i].name, extra) == 0)
      {
        for (k = 0; k < 8; k++)
        {
          value->entries[i].words[k] = source->words[k];
        }
        value->entries[i].id = *fourth;
        return 1;
      }
    }
    up116_callee_00378830(&value->entries[count], extra, 0x80);
    slot = value->count;
    for (k = 0; k < 8; k++)
    {
      value->entries[slot].words[k] = source->words[k];
    }
    value->entries[slot].id = *fourth;
    value->count = value->count + 1;
    return 1;
  }
  return 0;
}
