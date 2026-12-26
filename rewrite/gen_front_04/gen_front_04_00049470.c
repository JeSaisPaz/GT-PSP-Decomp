/* GT PSP EBOOT 0x00049470 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_04_00049470(void *value, u32 value2)
{
  GenFrame_00049470 frame;
  void *handle;
  u32 result;
  handle = gen_callee_55f68e_00049448(value2);
  result = gen_callee_575e13_000935c8();
  gen_callee_ea40ef_002910d0(frame.f_20, 0, result, 0x10);
  gen_callee_f6b914_fix60ff94_000935d0(handle, GT_LOAD_P(GenObj_front_04_GenObjNest_00049470_1, frame.f_20[0])->f_14);
  gen_callee_fdebd6_00272abc(value, frame.f_20);
  gen_callee_3403e7_002579ec(frame.f_20);
  return value;
}
