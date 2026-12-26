/* GT PSP EBOOT 0x002328a4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002328a4(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_ec12a7 *object4)
{
  GenFrame_002328a4 frame;
  u8 result;
  s32 state;
  u32 *handle;
  GenObj_save_23_002328a4_ptr2 *entry;
  u32 result2;
  u32 result3;
  (void) value;
  GT_STORE_P(frame.f_3c[0] , gen_arru8_00570fdc);
  GT_STORE_P(frame.f_40 , gen_arru8_00570fdc);
  if (value3 == 3)
  {
    result3 = 0x3f800000;
    result = 0;
    label_1:
    entry = GT_LOAD_P(GenObj_save_23_002328a4_ptr2, object4->f_8);

    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002328a4_ptr2, entry->f_0);
    }
    result2 = GT_LOAD_FN(GenVfn_002328a4_1, GT_LOAD_P(GenVt_002328a4_ptr2, entry->f_0)->f_3c)(entry);
  }
  else
  {
    if (3 < value3)
    {
      if (value3 == 4)
      {
        result3 = 0x3f800000;
        entry = GT_LOAD_P(GenObj_save_23_002328a4_ptr2, object4->f_c);
      }
      else
      {
        if (value3 != 5)
          goto label_2;
        entry = GT_LOAD_P(GenObj_save_23_002328a4_ptr2, object4->f_10);
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
          state = 0;
        }
        else
        {
          state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002328a4_ptr2, entry->f_0);
        }
        result3 = gt_fpu_bits(GT_LOAD_FN(GenVfn_002328a4_1_f, GT_LOAD_P(GenVt_002328a4_ptr2, entry->f_0)->f_54)(entry));
        entry = GT_LOAD_P(GenObj_save_23_002328a4_ptr2, object4->f_c);
      }
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002328a4_ptr2, entry->f_0);
      }
      result = GT_LOAD_FN(GenVfn_002328a4_2, GT_LOAD_P(GenVt_002328a4_ptr2, entry->f_0)->f_30)(entry);
      goto label_1;
    }
    if (value3 != 2)
      goto label_2;
    result2 = 0xffffffff;
    result3 = 0x3f800000;
    result = 0;
  }
  entry = GT_LOAD_P(GenObj_save_23_002328a4_ptr2, object4->f_4);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
    state = 0;
  }
  else
  {
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002328a4_ptr2, entry->f_0);
  }
  GT_LOAD_FN(GenVfn_002328a4_3, GT_LOAD_P(GenVt_002328a4_ptr2, entry->f_0)->f_c)(&frame.f_44, entry);
  gen_callee_4782e4_003815e0(frame.f_3c, &frame.f_44);
  if ((GT_LOAD_P(u8, frame.f_44) + (-0xc)) == gen_arru8_00570fd0)
  {
    entry = GT_LOAD_P(GenObj_save_23_002328a4_ptr2, object4->f_0);
  }
  else
  {
    state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff);
    if (state < 1)
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_44) + (-0xc), &frame.f_4d);
      entry = GT_LOAD_P(GenObj_save_23_002328a4_ptr2, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_002328a4_ptr2, object4->f_0);
    }
  }
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
    state = 0;
  }
  else
  {
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002328a4_ptr2, entry->f_0);
  }
  GT_LOAD_FN(GenVfn_002328a4_3, GT_LOAD_P(GenVt_002328a4_ptr2, entry->f_0)->f_c)(&frame.f_48, entry);
  gen_callee_4782e4_003815e0(&frame.f_40, &frame.f_48);
  if (((GT_LOAD_P(u8, frame.f_48) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_48) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_48) + (-0xc), &frame.f_4e);
  }
  gen_callee_1fdf6a_002314ec(&frame.f_4c, value2);
  if (frame.f_4c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8f04);
  }
  gen_callee_7a9db1_0023123c(gt_fpu_from_bits(result3), frame.f_4c, GT_LOAD_P(u8, frame.f_40), GT_LOAD_P(u8, frame.f_3c[0]), result2, result);
  gen_callee_5725f3_002579ec(&frame.f_4c);
  handle = ((void *) GT_LOAD_P(u8, frame.f_3c[0])) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(u8, frame.f_3c[0])) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, &frame.f_4f);
  }
  label_2:
  handle = ((void *) GT_LOAD_P(u8, frame.f_40)) + (-0xc);

  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(u8, frame.f_40)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, &frame.f_50);
  }
  return;
}
