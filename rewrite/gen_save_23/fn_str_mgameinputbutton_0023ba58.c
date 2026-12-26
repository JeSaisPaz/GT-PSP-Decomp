/* GT PSP EBOOT 0x0023ba58 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mgameinputbutton_0023ba58(u8 *object, void *object2)
{
  GenFrame_0023ba58 frame;
  gen_callee_de22f0_0023b5e4(frame.f_1c, object2);
  if (GT_LOAD_P(GenObj_save_23_GenObjNest_0023ba58_1, frame.f_1c[0]) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a70);
  }
  gen_callee_be5e01_00281b1c(&frame.f_20, GT_LOAD_P(GenObj_save_23_GenObjNest_0023ba58_1, frame.f_1c[0])->f_18);
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_20);
  }
  gen_callee_3403e7_002579ec(&frame.f_20);
  return gen_callee_3403e7_002579ec(frame.f_1c);
}
