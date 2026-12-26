/* GT PSP EBOOT 0x00237160 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00237160(u32 *object, void *object2)
{
  GenFrame_00237160 frame;
  gen_callee_f12bff_002369d0(&frame.f_20, object2);
  if (GT_LOAD_P(GenObj_save_23_GenObjNest_00237160_1, frame.f_20) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
  }
  gen_callee_3d8a37_00283eec(frame.f_1c, GenBitsF32(GT_LOAD_P(GenObj_save_23_GenObjNest_00237160_1, frame.f_20)->f_28));
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_1c);
  return gen_callee_3403e7_002579ec(&frame.f_20);
}
