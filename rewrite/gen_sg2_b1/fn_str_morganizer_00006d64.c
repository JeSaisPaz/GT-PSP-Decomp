/* GT PSP EBOOT 0x00006d64 - leaf helper */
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

void fn_str_morganizer_00006d64(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00006d64 frame;
  u32 result;
  void *handle;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_004030_00006d24(frame.f_1c, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00006d64_1, frame.f_1c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00494334);
    }
    handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00006d64_1, frame.f_1c[0])->f_e8_ptr);
    gen_callee_4e5b14_000257a8(&frame.f_20, value4);
    if (frame.f_20 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049434c);
    }
    result = gen_callee_1b9a7a_000254d0(frame.f_20);
    gen_callee_53ba62_00006a54(handle, result);
    gen_callee_5725f3_002579ec(&frame.f_20);
    gen_callee_3403e7_002579ec(frame.f_1c);
  }
  return;
}
