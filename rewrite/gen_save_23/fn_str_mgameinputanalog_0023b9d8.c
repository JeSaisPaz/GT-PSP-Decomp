/* GT PSP EBOOT 0x0023b9d8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mgameinputanalog_0023b9d8(u8 *object, void *object2)
{
  GenFrame_0023b9d8 frame;
  gen_callee_4fae80_0023b544(frame.f_1c, object2);
  if (GT_LOAD_P(GenObj_save_23_GenObjNest_0023b9d8_1, frame.f_1c[0]) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a5c);
  }
  gen_callee_be5e01_00281b1c(&frame.f_20, GT_LOAD_P(GenObj_save_23_GenObjNest_0023b9d8_1, frame.f_1c[0])->f_16);
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_20);
  }
  gen_callee_3403e7_002579ec(&frame.f_20);
  return gen_callee_3403e7_002579ec(frame.f_1c);
}
