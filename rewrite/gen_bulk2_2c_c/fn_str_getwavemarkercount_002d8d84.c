/* GT PSP EBOOT 0x002d8d84 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_str_getwavemarkercount_002d8d84(u32 value, s32 value2)
{
  GenObj_2c_c_002d8d84_tmp *entry;
  u32 word;
  entry = gen_callee_002d7278(value, gen_str_0048cfa8);
  word = 0;
  if ((((entry != 0) && (GT_LOAD_P(void, entry->f_28) != 0)) && ((-1) < value2)) && (value2 <= (entry->f_30 + (-1))))
  {
    word = *((u32 *) (((value2 * 8) + GT_LOAD_P(void, entry->f_28)) + 8));
  }
  return word;
}
