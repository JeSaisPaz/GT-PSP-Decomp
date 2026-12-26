/* GT PSP EBOOT 0x002d9b18 - leaf helper */
#include "gen_bulk2_2c_c.h"

s32 gen_2c_c_002d9b18(s32 value)
{
  GenObj_2c_c_002d9b18_tmp *entry;
  s32 word;
  entry = gen_callee_002d7314(gt_ptr_from_u32(value));
  word = 0;
  if ((entry != 0) && (entry->f_c < 0))
  {
    word = value + entry->f_8;
  }
  return word;
}
