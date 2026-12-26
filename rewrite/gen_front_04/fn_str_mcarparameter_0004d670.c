/* GT PSP EBOOT 0x0004d670 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_0004d670(u8 *object, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0004d670 frame;
  void *handle;
  void *handle2;
  u32 result;
  (void) value2;
  (void) value3;
  gen_callee_cc26a2_000507c4(frame.f_28, gt_ptr_from_u32(value2));
  if (frame.f_28[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004993bc);
  }
  handle = gen_callee_18f7a7_00050678(frame.f_28[0]);
  gen_callee_5725f3_002579ec(frame.f_28);
  gen_callee_9be2f7_000507c4(&frame.f_2c, value4);
  if (frame.f_2c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004993bc);
  }
  handle2 = gen_callee_c5c541_00050678(frame.f_2c);
  gen_callee_5725f3_002579ec(&frame.f_2c);
  result = gen_callee_228528_000a38b4(handle, handle2);
  gen_callee_be5e01_00281b1c(&frame.f_30, result);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_30);
  }
  return gen_callee_3403e7_002579ec(&frame.f_30);
}
