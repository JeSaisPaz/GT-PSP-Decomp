/* GT PSP EBOOT 0x00229378 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mpdinetworkuserid_00229378(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00229378 frame;
  void *handle;
  void *handle2;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_b7dd07_00229338(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a82a8);
    }
    handle = gen_callee_15d2eb_002291b8(frame.f_2c[0]);
    gen_callee_5725f3_002579ec(frame.f_2c);
    gen_callee_5cc72d_00229338(&frame.f_30, value4);
    if (frame.f_30 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a82a8);
    }
    handle2 = gen_callee_20ef0d_002291b8(frame.f_30);
    gen_callee_5725f3_002579ec(&frame.f_30);
    gen_callee_2af4ad_00305298(handle, handle2);
  }
  return;
}
