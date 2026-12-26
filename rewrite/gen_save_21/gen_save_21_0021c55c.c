/* GT PSP EBOOT 0x0021c55c - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021c55c(u8 *object)
{
  GenFrame_0021c55c frame;
  void *handle;
  u32 result;
  handle = gen_callee_39cc9e_002bf2a4();
  result = gen_callee_78cf0d_002bf308(handle);
  gen_callee_7fbf53_00293a6c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
