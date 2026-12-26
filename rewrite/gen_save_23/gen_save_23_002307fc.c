/* GT PSP EBOOT 0x002307fc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002307fc(void *value, u32 value2, s32 value3, void *value4)
{
  GenFrame_002307fc frame;
  (void) value2;
  if (value3 == 0)
  {
    gen_callee_68ee1a_002303c4(frame.f_1c, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_002307fc_1, frame.f_1c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e80);
    }
    if ((((void *) GT_LOAD_P(GenObj_save_23_GenObjNest_002307fc_1, frame.f_1c[0])) + 0x18) != value)
    {
      gen_callee_10fe37_00257ad8(value, GT_LOAD_P(GenObj_save_23_GenObjNest_002307fc_1, frame.f_1c[0])->f_18);
    }
    gen_callee_3403e7_002579ec(frame.f_1c);
  }
  else
    if (value3 == 1)
  {
    gen_callee_68ee1a_002303c4(&frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8e80);
    }
    gen_callee_57b859_00230244(frame.f_20, value4);
    gen_callee_5725f3_002579ec(&frame.f_20);
  }
  return;
}
