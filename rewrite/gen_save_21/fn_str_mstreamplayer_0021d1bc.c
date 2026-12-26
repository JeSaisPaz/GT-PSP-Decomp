/* GT PSP EBOOT 0x0021d1bc - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mstreamplayer_0021d1bc(u32 *object, u32 value2, s32 value3, GenObj_save_21_arg3_4d7485 *object4)
{
  GenFrame_0021d1bc frame;
  s32 state;
  u32 result;
  GenObj_save_21_0021d1bc_ptr *entry;
  float result2;
  float result3;
  result = 0;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_21_0021d1bc_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_14d76a_00257b7c(gen_str_004a67ec, 0);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021d1bc_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0021d1bc_1, GT_LOAD_P(GenVt_0021d1bc_ptr, entry->f_0)->f_c)(&frame.f_34, entry);
    if (value3 < 2)
    {
      result2 = 0.0f;
      result3 = 1.0f;
      result = 0;
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_21_0021d1bc_ptr, object4->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a67ec);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021d1bc_ptr, entry->f_0);
      }
      result3 = 1.0f;
      result = 0;
      result2 = GT_LOAD_FN(GenVfn_0021d1bc_3, GT_LOAD_P(GenVt_0021d1bc_ptr, entry->f_0)->f_54)(entry);
      if (2 < value3)
      {
        entry = GT_LOAD_P(GenObj_save_21_0021d1bc_ptr, object4->f_8);
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a67ec);
          state = 0;
        }
        else
        {
          state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021d1bc_ptr, entry->f_0);
        }
        result = 0;
        result3 = GT_LOAD_FN(GenVfn_0021d1bc_3, GT_LOAD_P(GenVt_0021d1bc_ptr, entry->f_0)->f_54)(entry);
        if (3 < value3)
        {
          entry = GT_LOAD_P(GenObj_save_21_0021d1bc_ptr, object4->f_c);
          if (entry == 0)
          {
            gen_callee_c7890d_00257b7c(gen_str_004a67ec);
            state = 0;
          }
          else
          {
            state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021d1bc_ptr, entry->f_0);
          }
          result = GT_LOAD_FN(GenVfn_0021d1bc_2, GT_LOAD_P(GenVt_0021d1bc_ptr, entry->f_0)->f_30)(entry);
        }
      }
    }
    gen_callee_d395f6_0021ccc8(&frame.f_38, value2);
    if (frame.f_38 == 0)
    {
      gen_callee_258272_00257b7c(gen_str_004a67f4);
    }
    result = gen_callee_cc274b_0021c8cc(result2, result3,gt_ptr_from_u32(frame.f_38), GT_LOAD_P(u8, frame.f_34), result);
    gen_callee_5725f3_002579ec(&frame.f_38);
    if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), frame.f_40);
    }
  }
  gen_callee_7fbf53_00293a6c(&frame.f_3c, result);
  if (object != (&frame.f_3c))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_3c);
  }
  return gen_callee_3403e7_002579ec(&frame.f_3c);
}
