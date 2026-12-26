/* GT PSP EBOOT 0x00040828 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mgadgetcondition_00040828(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00040828 frame;
  void *handle;
  void *handle2;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_95e424_000407e8(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498948);
    }
    handle = gen_callee_73bae4_00040634(frame.f_2c[0]);
    gen_callee_5725f3_002579ec(frame.f_2c);
    gen_callee_74860c_000407e8(&frame.f_30, value4);
    if (frame.f_30 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498948);
    }
    handle2 = gen_callee_45fb71_00040634(frame.f_30);
    gen_callee_5725f3_002579ec(&frame.f_30);
    gen_callee_970465_0008fc40(handle, handle2);
  }
  return;
}
