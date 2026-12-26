/* GT PSP EBOOT 0x0034eb08 - leaf helper */
#include "gen_bulk2_33_c.h"

s32 gen_33_c_0034eb08(GenObj_33_c_arg0_20387f *object, s32 value2, s32 value3)
{
  s32 word;
  word = 4;
  if (object->f_4 != 3)
  {
    word = 2;
  }
  return object->f_0 + (word * (value2 + (((object->f_8 + 0x3fU) & 0xffffffc0) * value3)));
}
