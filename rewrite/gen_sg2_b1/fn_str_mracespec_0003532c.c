/* GT PSP EBOOT 0x0003532c - leaf helper */
#include "gen_sg2_b1.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

u32 fn_str_mracespec_0003532c(s32 *object, void *object2)
{
  u64 code;
  GenFrame_0003532c frame;
  u32 result;
  s32 state;
  u8 *handle;
  s32 offset;
  s32 state2;
  gen_callee_d1db23_00034fbc(&frame.f_2c, object2);
  if (frame.f_2c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00497bf8);
  }
  result = gen_callee_933ec3_00034dc4(frame.f_2c);
  gen_callee_5725f3_002579ec(&frame.f_2c);
  state = gen_callee_c8c0a3_0012e05c(result);
  gen_callee_0f94bd_00294c1c(frame.f_28, state);
  if (0 < state)
  {
    offset = 0;
    do
    {
      state2 = offset + 1;
      handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0003532c_1, frame.f_28[0])->f_14_ptr) + (offset * 4);
      code = gen_callee_ec8d4b_0012e100(result, offset);
      gen_callee_e90c9d_00259ee8(&frame.f_30, 0, (u32) code, (u32) (code >> 32));
      if (((void *) handle) != (&frame.f_30))
      {
        gen_callee_a4acde_00257ad8(handle, frame.f_30);
      }
      gen_callee_3403e7_002579ec(&frame.f_30);
      offset = state2;
    }
    while (state != state2);
  }
  if (((void *) object) != frame.f_28)
  {
    gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0003532c_1, frame.f_28[0]));
  }
  return gen_callee_3403e7_002579ec(frame.f_28);
}
