/* GT PSP EBOOT 0x002386b8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002386b8(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_11d675 *object4)
{
  GenFrame_002386b8 frame;
  s32 state;
  u32 result;
  u32 result2;
  s32 state2;
  u32 *handle;
  GenObj_save_23_002386b8_ptr2 *entry;
  float fvalue;
  (void) value;
  (void) value2;
  GT_STORE_P(frame.f_48 , gen_arru8_00570fdc);
  gen_callee_f12bff_002369d0(&frame.f_44, gt_ptr_from_u32(value2));
  state2 = frame.f_44;
  if (frame.f_44 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
  }
  state = frame.f_44;
  result = gen_callee_e29f43_00236310(state2);
  state2 = state;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
    state2 = frame.f_44;
  }
  result2 = gen_callee_0ce669_00236318(gt_ptr_from_u32(state));
  if (state2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
  }
  fvalue = gen_callee_9a0fb1_00236320(state2);
  if (value3 == 2)
  {
    label_1:
    entry = GT_LOAD_P(GenObj_save_23_002386b8_ptr2, object4->f_4);

    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
      state2 = 0;
    }
    else
    {
      (void) state2;
    }
    result = GT_LOAD_FN(GenVfn_002386b8_1, GT_LOAD_P(GenVt_002386b8_ptr2, entry->f_0)->f_3c)(entry);
    entry = GT_LOAD_P(GenObj_save_23_002386b8_ptr2, object4->f_0);
  }
  else
  {
    if (2 < value3)
    {
      if (value3 != 3)
      {
        if (value3 != 4)
          goto label_2;
        entry = GT_LOAD_P(GenObj_save_23_002386b8_ptr2, object4->f_c);
        if (entry == 0)
        {
          gen_callee_c7890d_00257b7c(gen_str_004a9518);
          state2 = 0;
        }
        else
        {
          (void) state2;
        }
        fvalue = GT_LOAD_FN(GenVfn_002386b8_1_f, GT_LOAD_P(GenVt_002386b8_ptr2, entry->f_0)->f_54)(entry);
      }
      entry = GT_LOAD_P(GenObj_save_23_002386b8_ptr2, object4->f_8);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9518);
        state2 = 0;
      }
      else
      {
        (void) state2;
      }
      result2 = GT_LOAD_FN(GenVfn_002386b8_1, GT_LOAD_P(GenVt_002386b8_ptr2, entry->f_0)->f_30)(entry);
      result2 = result2 & 0xff;
      goto label_1;
    }
    if (value3 != 1)
      goto label_2;
    entry = GT_LOAD_P(GenObj_save_23_002386b8_ptr2, object4->f_0);
  }
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9518);
    state2 = 0;
  }
  else
  {
    (void) state2;
  }
  GT_LOAD_FN(GenVfn_002386b8_2, GT_LOAD_P(GenVt_002386b8_ptr2, entry->f_0)->f_c)(&frame.f_4c, entry);
  gen_callee_4782e4_003815e0(&frame.f_48, &frame.f_4c);
  if ((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) == gen_arru8_00570fd0)
  {
  }
  else
  {
    state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff);
    if (state2 < 1)
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_4c) + (-0xc), frame.f_4f);
    }
    else
    {
    }
  }
  if (frame.f_44 == 0)
  {
    gen_callee_af4c2e_00257b7c(gen_str_004a9544);
  }
  gen_callee_90b081_002365bc(fvalue, frame.f_44, GT_LOAD_P(u8, frame.f_48), result, result2);
  label_2:
  gen_callee_49808a_002579ec(&frame.f_44);

  handle = ((void *) GT_LOAD_P(u8, frame.f_48)) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state2 = gen_callee_311373_0035c804(((void *) GT_LOAD_P(u8, frame.f_48)) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, &frame.f_50);
  }
  return;
}
