/* GT PSP EBOOT 0x0022b800 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022b800(u8 *object)
{
  GenFrame_0022b800 frame;
  void *handle;
  u32 result;
  handle = gen_callee_9adaf2_0030580c(GT_LOAD_P(void, gen_ptr_004f2648));
  result = gen_callee_2abdf4_003049f8(handle);
  gen_callee_7fbf53_00293a6c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
