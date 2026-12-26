/* GT PSP EBOOT 0x00218704 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_musbpspcommpsp_00218704(u32 *object, u32 value2, s32 value3, GenObj_save_21_arg3_0fdf9b *object4)
{
  GenFrame_00218704 frame;
  u32 result;
  u32 result2;
  u32 result3;
  s32 state;
  GenObj_save_21_00218704_ptr *entry;
  (void) value2;
  if (value3 == 2)
  {
    gen_callee_16d70a_00218370(&frame.f_34, gt_ptr_from_u32(value2));
    if (frame.f_34 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6224);
    }
    result = gen_callee_10ce88_002180f4(frame.f_34);
    gen_callee_5725f3_002579ec(&frame.f_34);
    entry = GT_LOAD_P(GenObj_save_21_00218704_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a621c);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00218704_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00218704_1, GT_LOAD_P(GenVt_00218704_ptr, entry->f_0)->f_c)(frame.f_30, entry);
    entry = GT_LOAD_P(GenObj_save_21_00218704_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a621c);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00218704_ptr, entry->f_0);
    }
    result2 = GT_LOAD_FN(GenVfn_00218704_2, GT_LOAD_P(GenVt_00218704_ptr, entry->f_0)->f_dc)(entry, 0);
    entry = GT_LOAD_P(GenObj_save_21_00218704_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a621c);
    }
    result3 = GT_LOAD_FN(GenVfn_00218704_3, GT_LOAD_P(GenVt_00218704_ptr, entry->f_0)->f_d8)(entry);
    result = gen_callee_e9d6d3_002181e0(result, GT_LOAD_P(u8, frame.f_30[0]), result2, result3);
    gen_callee_be5e01_00281b1c(&frame.f_38, result);
    if (object != (&frame.f_38))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_38);
    }
    gen_callee_3403e7_002579ec(&frame.f_38);
    if (((GT_LOAD_P(u8, frame.f_30[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_30[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_30[0]) + (-0xc), frame.f_40);
    }
  }
  else
  {
    gen_callee_be5e01_00281b1c(&frame.f_3c, 1);
    if (object != (&frame.f_3c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_3c);
    }
    gen_callee_3403e7_002579ec(&frame.f_3c);
  }
  return;
}
