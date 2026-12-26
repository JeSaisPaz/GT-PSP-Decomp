/* GT PSP EBOOT 0x002f402c - leaf helper */
#include "gen_bulk2_2c_g.h"

s32 gen_2c_g_002f402c(GenObj_2c_g_arg0_375082 *value)
{
  u16 offset;
  s16 word;
  u32 state;
  u32 state2;
  GenObj_2c_g_002f402c_tmp3 *entry;
  u32 offset2;
  if (0 < value->f_2e)
  {
    return (s32) value->f_2e;
  }
  offset = value->f_1e;
  state2 = 0;
  if (offset != 0)
  {
    entry = GT_LOAD_P(GenObj_2c_g_002f402c_tmp3, value->f_58);
    offset2 = 0;
    state2 = 0;
    do
    {
      offset2 = offset2 + 1;
      state = ((u32) entry->f_6) + ((u32) entry->f_4);
      if (state2 < state)
      {
        state2 = state;
      }
      entry = ((void *) entry) + 8;
    }
    while (offset2 < offset);
  }
  word = ((((s16) state2) * 4) + ((((u16) value->f_20) + offset) * 4)) + 0x30;
  value->f_2e = word;
  return (s32) word;
}
