/* GT PSP EBOOT 0x000348bc - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front02_000348bc(void *value, u32 value2)
{
  GenFrame_000348bc frame;
  void *handle;
  GenFp_000348bc_ptr word;
  handle = gen_callee_000334a0(value2, 0);
  gen_callee_0027d3f4(&frame.f_2c);
  gen_callee_00034380(frame.f_28, handle, 0);
  if (GT_LOAD_P(GenObj_front02_000348bc_obj1, frame.f_2c) == 0)
  {
    gen_callee_00257b7c(gen_arru8_00497b48);
  }
  word = GT_LOAD_FN(GenFp_000348bc_ptr, GT_LOAD_P(GenVt_000348bc_obj1, GT_LOAD_P(GenObj_front02_000348bc_obj1, frame.f_2c)->f_0)->f_a0);
  gen_callee_00281b1c(frame.f_30, 0);
  (*word)(GT_LOAD_P(GenObj_front02_000348bc_obj1, frame.f_2c), frame.f_30, frame.f_28);
  gen_callee_002579ec(frame.f_30);
  gen_callee_002579ec(frame.f_28);
  gen_callee_00272abc(value, &frame.f_2c);
  gen_callee_002579ec(&frame.f_2c);
  return value;
}
