/* GT PSP EBOOT 0x002f2dcc - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f2dcc(GenObj_2c_g_arg0_df132c *value, s32 value2)
{
  GenObj_2c_g_002f2dcc_tmp *entry;
  u16 *cursor;
  u32 state;
  s32 offset;
  s32 offset2;
  cursor = GT_LOAD_P(void, value->f_30);
  if ((cursor != 0) && (value2 < ((s32) ((u32) (*cursor)))))
  {
    state = (u32) value->f_14;
    cursor = cursor + (value2 * state);
    if (state != 0)
    {
      offset2 = 0;
      offset = 0;
      entry = GT_LOAD_P(GenObj_2c_g_002f2dcc_tmp, value->f_18);
      while (1)
      {
        cursor = cursor + 1;
        offset2 = offset2 + 1;
        entry = ((void *) entry) + offset;
        offset = offset + 0x98;
        if (((s16) entry->f_8a) != (*cursor))
        {
          entry->f_8a = *cursor;
          gen_callee_002f2d2c(value, entry, 0xffffffff);
          state = (u32) value->f_14;
        }
        if (((s32) state) <= offset2)
          break;
        entry = GT_LOAD_P(GenObj_2c_g_002f2dcc_tmp, value->f_18);
      }

    }
  }
  return;
}
