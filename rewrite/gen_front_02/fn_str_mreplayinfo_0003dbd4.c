/* GT PSP EBOOT 0x0003dbd4 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mreplayinfo_0003dbd4(u8 *object, void *object2)
{
  GenFrame_0003dbd4 frame;
  void *handle;
  u32 result;
  u32 result2;
  gen_callee_0003d8b4(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00498584);
  }
  handle = gen_callee2_0003d77c(frame.f_1c[0]);
  gen_callee2_002579ec(frame.f_1c);
  result = gen_callee_0008ab9c(handle);
  result2 = gen_callee_0008bc14(gt_ptr_from_u32(result));
  gen_callee_00281b1c(&frame.f_20, result2);
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee4_00257ad8(object, frame.f_20);
  }
  return gen_callee_002579ec(&frame.f_20);
}
