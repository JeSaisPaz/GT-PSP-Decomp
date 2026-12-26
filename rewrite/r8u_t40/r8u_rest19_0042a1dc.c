/* GT PSP EBOOT 0x0042a1dc - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r8u_rest19_0042a1dc(GenObj_rest19_arg0_2111a3 *value, u32 *object2, u32 *object3)
{
  GenFrame_0042a1dc frame;
  u8 word;
  void *handle;
  u32 result;
  u32 *handle2;
  s32 *handle3;
  u32 *handle4;
  handle4 = &frame.f_2c;
  do
  {
    handle2 = R8U_P(R8U_A((void *) handle4) + 4);
    gen_callee_d4a319_00272aa0(handle4);
    handle4 = handle2;
  }
  while (R8U_A(&frame.f_24) != R8U_A(handle2));
  if (R8U_A(&frame.f_2c) != R8U_A(object2))
  {
    gen_callee_421647_00257ad8(&frame.f_2c, *object2);
  }
  if (R8U_A(&frame.f_28) != R8U_A(object3))
  {
    gen_callee_421647_00257ad8(&frame.f_28, *object3);
  }
  gen_callee_d4a319_00272aa0(&frame.f_30);
  handle3 = GT_LOAD_P(void, value->f_4);
  if (handle3 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ae328);
    handle = 0;
  }
  else
  {
    handle = R8U_P(*handle3);
  }
  GT_LOAD_FN(GenVfn_0042a1dc_1, ((GenVt_0042a1dc_tmp *) handle)->f_cc)(handle3, &frame.f_30, 2, &frame.f_2c);
  if (GT_LOAD_P(GenObj_rest19_GenObjNest_0042a1dc_1, frame.f_30) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ae328);
    handle = 0;
  }
  else
  {
    handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_GenObjNest_0042a1dc_1, frame.f_30)->f_0_ptr);
  }
  result = GT_LOAD_FN(GenVfn_0042a1dc_2, ((GenVt_0042a1dc_tmp *) handle)->f_30)(GT_LOAD_P(GenObj_rest19_GenObjNest_0042a1dc_1, frame.f_30));
  gen_callee_3403e7_002579ec(&frame.f_30);
  handle4 = &frame.f_28;
  do
  {
    gen_callee_3403e7_002579ec(handle4);
    word = R8U_A(&frame.f_2c) != R8U_A(handle4);
    handle4 = R8U_P(R8U_A((void *) handle4) + (-4));
  }
  while (word);
  return result;
}
