/* GT PSP EBOOT 0x00041910 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mgamecondition_00041910(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00041910 frame;
  void *handle;
  void *handle2;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_745773_000418d0(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498a90);
    }
    handle = gen_callee_01e60e_00041798(frame.f_2c[0]);
    gen_callee_5725f3_002579ec(frame.f_2c);
    gen_callee_f59803_000418d0(&frame.f_30, value4);
    if (frame.f_30 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498a90);
    }
    handle2 = gen_callee_427d09_00041798(frame.f_30);
    gen_callee_5725f3_002579ec(&frame.f_30);
    gen_callee_e971d6_00090098(handle, handle2);
  }
  return;
}
