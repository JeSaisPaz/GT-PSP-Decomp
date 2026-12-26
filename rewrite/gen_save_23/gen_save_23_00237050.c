/* GT PSP EBOOT 0x00237050 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00237050(u32 *object, void *object2)
{
  GenFrame_00237050 frame;
  u32 result;
  gen_callee_f12bff_002369d0(&frame.f_20, object2);
  if (frame.f_20 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
  }
  result = gen_callee_52ed30_00236318(gt_ptr_from_u32(frame.f_20));
  gen_callee_be5e01_00281b1c(frame.f_1c, result);
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_1c);
  return gen_callee_5725f3_002579ec(&frame.f_20);
}
