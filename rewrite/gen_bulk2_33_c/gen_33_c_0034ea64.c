/* GT PSP EBOOT 0x0034ea64 - leaf helper */
#include "gen_bulk2_33_c.h"

u32 gen_33_c_0034ea64(GenObj_33_c_arg0_f375ee *object, void *value2)
{
  s32 word;
  gen_callee_00350808(value2);
  word = 4;
  if (object->f_4 != 3)
  {
    word = 2;
  }
  gen_callee_0034e36c(value2, object->f_0, object->f_4, 0, object->f_18, object->f_1c, 0, word * ((object->f_8 + 0x3f) & 0xffffffc0));
  gen_callee_0034e560(value2, 5, 1);
  return gen_callee_0034e560(value2, 6, 1);
}
