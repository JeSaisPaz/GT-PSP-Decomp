/* GT PSP EBOOT 0x003ba850 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003ba850(GenObj_38_d_arg2_e21b16 *value, s32 value2, GenObj_38_d_arg2_e21b16 *value3)
{
  u32 word;
  u32 word2;
  s32 offset;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      if (value != 0)
      {
        gen_callee_0039032c(value, value3);
        word = value3->f_8;
        word2 = value3->f_c;
        value->f_4 = value3->f_4;
        value->f_8 = word;
        value->f_c = word2;
      }
      value = ((void *) value) + 0x10;
    }
    while (value2 != offset);
  }
  return;
}
