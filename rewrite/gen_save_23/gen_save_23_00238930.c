/* GT PSP EBOOT 0x00238930 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00238930(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_92b954 *object4)
{
  GenFrame_00238930 frame;
  s32 state;
  u32 result;
  s32 state2;
  u32 *handle;
  GenObj_save_23_00238930_ptr2 *entry;
  float fvalue;
  (void) value;
  (void) value2;
  GT_STORE_P(frame.f_38 , gen_arru8_00570fdc);
  gen_callee_f12bff_002369d0(&frame.f_34, gt_ptr_from_u32(value2));
  state2 = frame.f_34;
  if (frame.f_34 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
  }
  state = frame.f_34;
  result = gen_callee_0ce669_00236318(gt_ptr_from_u32(state2));
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
  }
  fvalue = gen_callee_9a0fb1_00236320(state);
  if (value3 == 2)
  {
    label_1:
    entry = GT_LOAD_P(GenObj_save_23_00238930_ptr2, object4->f_4);

    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
      state2 = 0;
    }
    else
    {
      (void) state2;
    }
    result = GT_LOAD_FN(GenVfn_00238930_1, GT_LOAD_P(GenVt_00238930_ptr2, entry->f_0)->f_30)(entry);
    result = result & 0xff;
    entry = GT_LOAD_P(GenObj_save_23_00238930_ptr2, object4->f_0);
  }
  else
  {
    if (value3 == 3)
    {
      entry = GT_LOAD_P(GenObj_save_23_00238930_ptr2, object4->f_8);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9518);
        state2 = 0;
      }
      else
      {
        (void) state2;
      }
      fvalue = GT_LOAD_FN(GenVfn_00238930_1_f, GT_LOAD_P(GenVt_00238930_ptr2, entry->f_0)->f_54)(entry);
      goto label_1;
    }
    if (value3 != 1)
      goto label_2;
    entry = GT_LOAD_P(GenObj_save_23_00238930_ptr2, object4->f_0);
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
  GT_LOAD_FN(GenVfn_00238930_2, GT_LOAD_P(GenVt_00238930_ptr2, entry->f_0)->f_c)(&frame.f_3c, entry);
  gen_callee_4782e4_003815e0(&frame.f_38, &frame.f_3c);
  if ((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) == gen_arru8_00570fd0)
  {
  }
  else
  {
    state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff);
    if (state2 < 1)
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), frame.f_3f);
    }
    else
    {
    }
  }
  if (frame.f_34 == 0)
  {
    gen_callee_af4c2e_00257b7c(gen_str_004a9544);
  }
  gen_callee_55bba7_00236520(fvalue, frame.f_34, GT_LOAD_P(u8, frame.f_38), result);
  label_2:
  gen_callee_49808a_002579ec(&frame.f_34);

  handle = ((void *) GT_LOAD_P(u8, frame.f_38)) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state2 = gen_callee_311373_0035c804(((void *) GT_LOAD_P(u8, frame.f_38)) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, &frame.f_40);
  }
  return;
}
