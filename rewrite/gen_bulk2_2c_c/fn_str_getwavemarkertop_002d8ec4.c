/* GT PSP EBOOT 0x002d8ec4 - leaf helper */
#include "gen_bulk2_2c_c.h"

s32 fn_str_getwavemarkertop_002d8ec4(u32 value, s32 value2, u32 *object3)
{
  GenObj_2c_c_002d8ec4_tmp *entry;
  GenObj_2c_c_002d8ec4_tmp2 *entry2;
  s32 word;
  entry = gen_callee_002d7278(value, gen_str_0048cfd0);
  word = 0;
  if ((((entry != 0) && (GT_LOAD_P(GenObj_2c_c_002d8ec4_tmp2, entry->f_28) != 0)) && ((-1) < value2)) && ((entry2 = (void *) ((value2 * 8) + GT_LOAD_P(u8, entry->f_28)), value2 <= (entry->f_30 + (-1)))))
  {
    *object3 = entry2->f_8;
    word = entry->f_14 + entry2->f_c;
  }
  return word;
}
