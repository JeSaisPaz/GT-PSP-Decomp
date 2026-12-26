/* GT PSP EBOOT 0x00050908 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcarparameter_00050908(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00050908 frame;
  void *handle;
  void *handle2;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_cc26a2_000507c4(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a188);
    }
    handle = gen_callee_18f7a7_00050678(frame.f_2c[0]);
    gen_callee_5725f3_002579ec(frame.f_2c);
    gen_callee_9be2f7_000507c4(&frame.f_30, value4);
    if (frame.f_30 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a188);
    }
    handle2 = gen_callee_c5c541_00050678(frame.f_30);
    gen_callee_5725f3_002579ec(&frame.f_30);
    gen_callee_34ca2b_000a2c18(handle, handle2);
  }
  return;
}
