/* GT PSP EBOOT 0x002cd700 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cd700(GenObj_2c_a_arg0_12c315 *value)
{
  u8 word;
  s32 offset;
  offset = 3;
  do
  {
    word = offset != 0;
    offset = offset + (-1);
  }
  while (word);
  value->f_1c0 = 0;
  gen_callee_002cd528(value);
  gen_callee_002cd660(value);
  return;
}
