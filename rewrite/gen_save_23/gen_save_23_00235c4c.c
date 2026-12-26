/* GT PSP EBOOT 0x00235c4c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00235c4c(u32 *object, void *object2)
{
  GenFrame_00235c4c frame;
  gen_callee_9ad877_00235af0(&frame.f_20, object2);
  if (GT_LOAD_P(GenObj_save_23_GenObjNest_00235c4c_1, frame.f_20) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9480);
  }
  gen_callee_be5e01_00281b1c(frame.f_1c, GT_LOAD_P(GenObj_save_23_GenObjNest_00235c4c_1, frame.f_20)->f_20);
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_1c);
  return gen_callee_3403e7_002579ec(&frame.f_20);
}
