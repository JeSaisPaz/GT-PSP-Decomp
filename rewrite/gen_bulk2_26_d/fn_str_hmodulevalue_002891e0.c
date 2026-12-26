/* GT PSP EBOOT 0x002891e0 - leaf helper */
#include "gen_bulk2_26_d.h"

void fn_str_hmodulevalue_002891e0(u32 value, u32 value2, void *value3)
{
  GenFrame_002891e0 frame;
  void *handle;
  gen_callee_00299d14(&frame.f_30);
  if (frame.f_30 == 0)
  {
    gen_callee_00257b7c(gen_str_004add6c);
  }
  handle = gen_callee_00297c30(frame.f_30);
  gen_callee_00257a78(frame.f_2c, handle);
  gen_callee2_002579ec(&frame.f_30);
  gen_callee_00277544(&frame.f_28, gen_arru8_004f2f04, frame.f_2c);
  if (GT_LOAD_P(GenObj_26_d_002891e0_obj1, frame.f_28) == 0)
  {
    gen_callee_00257b7c(gen_str_004add74);
  }
  GT_LOAD_FN(GenVfn_002891e0_1, GT_LOAD_P(GenVt_002891e0_obj1, GT_LOAD_P(GenObj_26_d_002891e0_obj1, frame.f_28)->f_0)->f_28)(GT_LOAD_P(GenObj_26_d_002891e0_obj1, frame.f_28), value);
  gen_callee_00288e2c(&frame.f_24, value, value3);
  if (GT_LOAD_P(GenObj_26_d_002891e0_obj2, frame.f_24) != 0)
  {
    GT_LOAD_FN(GenVfn_002891e0_1, GT_LOAD_P(GenVt_002891e0_obj2, GT_LOAD_P(GenObj_26_d_002891e0_obj2, frame.f_24)->f_0)->f_1c)(GT_LOAD_P(GenObj_26_d_002891e0_obj2, frame.f_24), value2);
  }
  gen_callee_002579ec(&frame.f_24);
  gen_callee_002579ec(&frame.f_28);
  gen_callee_002579ec(frame.f_2c);
  return;
}
