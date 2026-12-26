/* GT PSP EBOOT 0x00239e1c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00239e1c(u32 *object, u32 value2, s32 value3, GenObj_save_23_arg3_ad4c73 *object4)
{
  GenFrame_00239e1c frame;
  s32 state;
  u32 result;
  GenObj_save_23_00239e1c_ptr *entry;
  u32 result2;
  (void) value2;
  if (2 < value3)
  {
    gen_callee_d79b62_002398b0(&frame.f_38, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_00239e1c_1, frame.f_38) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004a98cc);
    }
    result2 = GT_LOAD_P(GenObj_save_23_GenObjNest_00239e1c_1, frame.f_38)->f_14;
    gen_callee_3403e7_002579ec(&frame.f_38);
    entry = GT_LOAD_P(GenObj_save_23_00239e1c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9898);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00239e1c_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00239e1c_1, GT_LOAD_P(GenVt_00239e1c_ptr, entry->f_0)->f_c)(&frame.f_34, entry);
    entry = GT_LOAD_P(GenObj_save_23_00239e1c_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9898);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00239e1c_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00239e1c_1, GT_LOAD_P(GenVt_00239e1c_ptr, entry->f_0)->f_c)(&frame.f_30, entry);
    entry = GT_LOAD_P(GenObj_save_23_00239e1c_ptr, object4->f_8);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9898);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00239e1c_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00239e1c_1, GT_LOAD_P(GenVt_00239e1c_ptr, entry->f_0)->f_c)(frame.f_2c, entry);
    result = 0x400;
    if (3 < value3)
    {
      entry = GT_LOAD_P(GenObj_save_23_00239e1c_ptr, object4->f_c);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9898);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00239e1c_ptr, entry->f_0);
      }
      result = GT_LOAD_FN(GenVfn_00239e1c_2, GT_LOAD_P(GenVt_00239e1c_ptr, entry->f_0)->f_3c)(entry);
    }
    result2 = gen_callee_617ffe_00307cbc(result2, GT_LOAD_P(u8, frame.f_34), GT_LOAD_P(u8, frame.f_30), GT_LOAD_P(u8, frame.f_2c[0]), result);
    gen_callee_be5e01_00281b1c(&frame.f_3c, result2);
    if (object != (&frame.f_3c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_3c);
    }
    gen_callee_3403e7_002579ec(&frame.f_3c);
    if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_3e);
    }
    if (((GT_LOAD_P(u8, frame.f_30) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_30) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_30) + (-0xc), &frame.f_3f);
    }
    if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_40);
    }
  }
  return;
}
