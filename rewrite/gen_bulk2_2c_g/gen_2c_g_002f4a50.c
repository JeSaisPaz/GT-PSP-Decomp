/* GT PSP EBOOT 0x002f4a50 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f4a50(GenObj_2c_g_arg0_3332cf *object)
{
  u32 word;
  gen_callee_0034f7bc(GT_LOAD_P(GenObj_2c_g_GenObjNest_002f4a50_1, object->f_2c)->f_30);
  word = object->f_0;
  if ((word & 0x20) != 0)
  {
    gen_callee_00355adc(object->f_10);
    gen_callee_00355adc(object->f_1c);
    word = object->f_0;
  }
  object->f_0 = word & 0xffffffdf;
  return;
}
