/* GT PSP EBOOT 0x0003e148 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mreplayinfo_0003e148(u8 *object, void *object2)
{
  GenFrame_0003e148 frame;
  void *handle;
  gen_callee_0003d8b4(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00498584);
  }
  handle = gen_callee2_0003d77c(frame.f_1c[0]);
  gen_callee2_002579ec(frame.f_1c);
  handle = gt_ptr_from_u32((u32) gen_callee_0008ab9c(handle));
  gen_callee_0027f160(&frame.f_20, __builtin_bswap64(*((u64 *) (((void *) handle) + 0xf8))));
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee4_00257ad8(object, frame.f_20);
  }
  return gen_callee_002579ec(&frame.f_20);
}
