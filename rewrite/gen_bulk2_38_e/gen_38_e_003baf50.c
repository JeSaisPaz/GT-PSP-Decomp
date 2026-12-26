/* GT PSP EBOOT 0x003baf50 - leaf helper */
#include "gen_bulk2_38_e.h"

GenObj_38_e_arg0_e21b16 *gen_38_e_003baf50(GenObj_38_e_arg0_e21b16 *value, void *value2, GenObj_38_e_arg0_e21b16 *value3)
{
  u32 word;
  u32 word2;
  for (; value != value2; value = ((void *) value) + 0x10)
  {
    if (value3 != 0)
    {
      gen_callee_0039032c(value3, value);
      word = value->f_8;
      word2 = value->f_c;
      value3->f_4 = value->f_4;
      value3->f_8 = word;
      value3->f_c = word2;
    }
    value3 = ((void *) value3) + 0x10;
  }

  return value3;
}
