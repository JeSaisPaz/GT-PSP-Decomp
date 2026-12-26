/* GT PSP EBOOT 0x0022c418 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022c418(u8 *object)
{
  GenFrame_0022c418 frame;
  s32 offset;
  offset = gen_callee_ee708e_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
  gen_callee_be5e01_00281b1c(frame.f_20, *((u32 *) gt_ptr_from_u32((u32) offset + 0x12a8)));
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
