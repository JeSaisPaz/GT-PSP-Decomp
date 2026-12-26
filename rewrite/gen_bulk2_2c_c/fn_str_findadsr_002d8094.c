/* GT PSP EBOOT 0x002d8094 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_str_findadsr_002d8094(u32 value, s32 value2)
{
  GenObj_2c_c_002d8094_tmp *entry;
  u32 word;
  entry = gen_callee_002d7278(value, gen_str_0048ce80);
  word = 0;
  if ((((entry != 0) && (GT_LOAD_P(void, entry->f_50) != 0)) && ((-1) < value2)) && (value2 <= (entry->f_54 + (-1))))
  {
    word = *((u32 *) (((value2 * 4) + GT_LOAD_P(void, entry->f_50)) + 8));
  }
  return word;
}
