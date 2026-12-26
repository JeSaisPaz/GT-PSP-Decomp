/* GT PSP EBOOT 0x0022c8c0 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022c8c0(u8 *object)
{
  GenFrame_0022c8c0 frame;
  GenObj_save_22_0022c8c0_tmp *entry;
  entry = gen_callee_93b1bb_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
  gen_callee_7fbf53_00293a6c(frame.f_20, (~entry->f_c) >> 0x1f);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
