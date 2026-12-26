/* GT PSP EBOOT 0x0022e678 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022e678(u32 value, u32 value2, s32 value3, GenObj_save_22_arg3_469abf *object4)
{
  GenFrame_0022e678 frame;
  s32 state;
  u32 result;
  u32 result2;
  GenObj_save_22_0022e678_ptr *entry;
  u8 result3;
  (void) value;
  if (0 < value3)
  {
    result3 = 1;
    if (1 < value3)
    {
      gen_callee_3bf759_00281940(frame.f_2c, ((void *) object4) + 4);
      if (frame.f_2c[0] == 0)
      {
        gen_callee_c7890d_00257b7c(gen_arru8_004a8ba0);
      }
      state = gen_callee_ba5d19_002815e8(frame.f_2c[0]);
      gen_callee_5725f3_002579ec(frame.f_2c);
      result3 = state == 1;
    }
    gen_callee_20c0f3_0022e598(&frame.f_30, value2);
    if (frame.f_30 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004a8ba8);
      entry = GT_LOAD_P(GenObj_save_22_0022e678_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_22_0022e678_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8b6c);
      state = 0;
    }
    else
    {
      (void) state;
    }
    result = GT_LOAD_FN(GenVfn_0022e678_1, GT_LOAD_P(GenVt_0022e678_ptr, entry->f_0)->f_dc)(entry, 0);
    entry = GT_LOAD_P(GenObj_save_22_0022e678_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8b6c);
    }
    result2 = GT_LOAD_FN(GenVfn_0022e678_2, GT_LOAD_P(GenVt_0022e678_ptr, entry->f_0)->f_d8)(entry);
    gen_callee_6a4d7f_0022e350(gt_ptr_from_u32(frame.f_30), result, result2, result3);
    gen_callee_5725f3_002579ec(&frame.f_30);
  }
  return;
}
