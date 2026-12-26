/* GT PSP EBOOT 0x003b9954 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003b9954(GenObj_38_d_arg2_e21b16 *value, void *value2, GenObj_38_d_arg2_e21b16 *value3)
{
  u32 word;
  u32 word2;
  if (value2 != value)
  {
    do
    {
      gen_callee_003917d8(value, value3);
      word2 = value3->f_8;
      word = value3->f_c;
      value->f_4 = value3->f_4;
      value->f_c = word;
      value->f_8 = word2;
      value = ((void *) value) + 0x10;
    }
    while (value2 != value);
  }
  return;
}
