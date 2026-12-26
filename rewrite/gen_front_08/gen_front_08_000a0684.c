/* GT PSP EBOOT 0x000a0684 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_front_08_arg0_9f2f37 *gen_front_08_000a0684(GenObj_front_08_arg0_9f2f37 *object, GenObj_front_08_arg1_39804e *value2)
{
  float fvalue;
  object->f_0 = GenBitsF32((u32) 0);
  object->f_4 = GenBitsF32((u32) 0);
  object->f_8 = GenBitsF32((u32) 0);
  object->f_c = 0;
  if (value2->f_18 != 0)
  {
    fvalue = gen_callee_f429ac_001524d8(value2->f_18);
    object->f_0 = fvalue;
    fvalue = gen_callee_d3cbd3_001524f0(value2->f_18_u32);
    object->f_4 = fvalue;
    fvalue = gen_callee_d85a08_001524e4(value2->f_18_u32);
    object->f_8 = fvalue;
  }
  return object;
}
