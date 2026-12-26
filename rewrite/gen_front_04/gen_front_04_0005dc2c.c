/* GT PSP EBOOT 0x0005dc2c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005dc2c(GenObj_front_04_arg0_e294ab *object, s32 value2, void *value3)
{
  s32 offset;
  if (value2 < 0)
  {
    return;
  }
  offset = gen_callee_47347e_000d8d28(GT_LOAD_P(GenObj_front_04_GenObjNest_0005dc2c_1, object->f_0)->f_5ac, value2);
  if ((offset != 0) && (value3 != 0))
  {
    gen_callee_287b91_000a2c18(value3, offset + 8);
  }
  gen_callee_454844_000d3d04(GT_LOAD_P(GenObj_front_04_GenObjNest_0005dc2c_1, object->f_0)->f_5ac, value2);
  return;
}
