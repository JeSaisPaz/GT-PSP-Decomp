/* GT PSP EBOOT 0x002d8a00 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 fn_str_iswaveloop_002d8a00(u32 value, s32 value2)
{
  GenObj_2c_c_002d8a00_tmp *entry;
  u32 word;
  entry = gen_callee_002d7278(value, gen_str_0048cf44);
  word = 0;
  if ((((entry != 0) && (GT_LOAD_P(void, entry->f_24) != 0)) && ((-1) < value2)) && (value2 <= (entry->f_30 + (-1))))
  {
    word = (~(*((u32 *) ((GT_LOAD_P(void, entry->f_24) + (value2 * 0x38)) + 0x2c)))) >> 0x1f;
  }
  return word;
}
