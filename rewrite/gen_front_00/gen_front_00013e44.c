/* GT PSP EBOOT 0x00013e44 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_00013e44(void *value, u32 value2)
{
  GenFrame_00013e44 frame;
  void *handle;
  u32 result;
  handle = gen_callee_00013dc8(value2);
  result = gen_callee_00013b08(handle);
  gen_callee_002910d0(frame.f_20, 0, result, 0x10);
  gen_calleefix1_00013b10(handle, GT_LOAD_P(GenObj_front_GenObjNest_00013e44_1, frame.f_20[0])->f_14);
  gen_callee2_00272abc(value, frame.f_20);
  gen_callee2_002579ec(frame.f_20);
  return value;
}
