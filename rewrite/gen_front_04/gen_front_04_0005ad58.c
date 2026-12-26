/* GT PSP EBOOT 0x0005ad58 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005ad58(GenObj_front_04_arg0_8ffe4f *object, u32 value2, s32 value3, void *value4)
{
  s32 offset;
  if (value3 < 0)
  {
    value3 = gen_callee_79fdb5_000f4a14(GT_LOAD_P(GenObj_front_04_GenObjNest_0005ad58_1, object->f_0)->f_5b4, value2);
  }
  offset = gen_callee_3b4a5c_000f4cc0(GT_LOAD_P(GenObj_front_04_GenObjNest_0005ad58_1, object->f_0)->f_5b4, value2, value3);
  gen_callee_9e56d1_00092efc(offset + 0x20, value4);
  return;
}
