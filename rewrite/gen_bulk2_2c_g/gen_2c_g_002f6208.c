/* GT PSP EBOOT 0x002f6208 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f6208(GenObj_2c_g_arg0_d92abb *value, u32 value2, s8 value3, u32 value4, u32 value5)
{
  GenFrame_002f6208 frame;
  u16 word;
  GenObj_2c_g_002f6208_tmp *entry;
  u32 result;
  if (value4 < value->f_10)
  {
    entry = (void *) ((u8 *) GT_LOAD_P(GenObj_2c_g_002f6208_tmp, value->f_30) + (value4 * 0x30));
    word = entry->f_2e;
    if (((word & 1) != 0) || (((s32) (((u32) word) << 0x1e)) < 0))
    {
      if (((u8) entry->f_13) == '\0')
      {
        if (value3 == '\0')
        {
          return;
        }
      }
      else
        if (value3 == '\0')
      {
        result = 0xffffffff;
        if ((word & 1) != 0)
        {
          result = (u32) entry->f_10;
        }
        gen_callee2_002f8c0c(value2, entry->f_14, ((u8) entry->f_13), result);
        return;
      }
      frame.f_20[0] = value2;
      gen_callee_00440434(value, frame.f_20, value4, value5, 5);
    }
  }
  return;
}
