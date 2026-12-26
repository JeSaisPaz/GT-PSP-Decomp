/* GT PSP EBOOT 0x0005ac28 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_04_0005ac28(GenObj_front_04_arg0_3ef4f8 *object, u32 value2)
{
  s32 offset;
  s32 word;
  u32 result;
  result = GT_LOAD_P(GenObj_front_04_GenObjNest_0005ac28_1, object->f_0)->f_5ac;
  offset = gen_callee_73ea8d_000da700(result, value2);
  word = offset + 8;
  if (offset == 0)
  {
    word = 0;
  }
  gen_callee_a22138_000d657c(result, value2);
  return word;
}
