/* GT PSP EBOOT 0x00049a48 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcardriverparameter_00049a48(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00049a48 frame;
  void *handle;
  void *handle2;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_233c0a_00049660(frame.f_2c, gt_ptr_from_u32(value2));
    if (frame.f_2c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499198);
    }
    handle = gen_callee_082a60_000493d8(frame.f_2c[0]);
    gen_callee_5725f3_002579ec(frame.f_2c);
    gen_callee_08fa4a_00049660(&frame.f_30, value4);
    if (frame.f_30 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499198);
    }
    handle2 = gen_callee_6b0eb2_000493d8(frame.f_30);
    gen_callee_5725f3_002579ec(&frame.f_30);
    gen_callee_954852_00093470(handle, handle2);
  }
  return;
}
