/* GT PSP EBOOT 0x0003328c - leaf helper */
#include "gen_front_02.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_0003328c(u32 value, s32 value2, GenObj_front02_arg2_766744 *object3)
{
  GenFrame_0003328c frame;
  u32 result;
  u32 result2;
  s32 state;
  GenObj_front02_0003328c_ptr *entry;
  u32 result3;
  (void) value;
  if (2 < value2)
  {
    entry = GT_LOAD_P(GenObj_front02_0003328c_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00497798);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0003328c_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0003328c_1, GT_LOAD_P(GenVt_0003328c_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    result = gen_callee_0031ca54(gen_arru8_004debdc, GT_LOAD_P(u8, frame.f_2c), 0xffffffff);
    entry = GT_LOAD_P(GenObj_front02_0003328c_ptr, object3->f_4);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00497798);
    }
    GT_LOAD_FN(GenVfn_0003328c_1, GT_LOAD_P(GenVt_0003328c_ptr, entry->f_0)->f_c)(frame.f_28, entry);
    result2 = gen_callee_0031ca54(gen_arru8_004debd4, GT_LOAD_P(u8, frame.f_28[0]), 0xffffffff);
    entry = GT_LOAD_P(GenObj_front02_0003328c_ptr, object3->f_8);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00497798);
    }
    result3 = gt_fpu_bits(GT_LOAD_FN(GenVfn_0003328c_2, GT_LOAD_P(GenVt_0003328c_ptr, entry->f_0)->f_54)(entry));
    gen_callee_0010c7a0(gt_fpu_from_bits(result3), result, result2);
    gen_callee_0010c6a4(0);
    if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_2f);
    }
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
    }
  }
  return;
}
