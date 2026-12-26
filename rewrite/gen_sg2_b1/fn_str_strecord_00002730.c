/* GT PSP EBOOT 0x00002730 - leaf helper */
#include "gen_sg2_b1.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void fn_str_strecord_00002730(u8 *object, u32 value2, s32 value3, GenObj_sg2_b1_arg3_d232c1 *object4)
{
  GenFrame_00002730 frame;
  u8 word;
  s32 state;
  s32 state2;
  u32 result;
  GenObj_sg2_b1_00002730_ptr *entry;
  if (value3 < 2)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_sg2_b1_00002730_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493da8);
    state = 0;
  }
  else
  {
    (void) state;
  }
  state = GT_LOAD_FN(GenVfn_00002730_1, GT_LOAD_P(GenVt_00002730_ptr, entry->f_0)->f_3c)(entry);
  entry = GT_LOAD_P(GenObj_sg2_b1_00002730_ptr, object4->f_4);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493da8);
  }
  state2 = GT_LOAD_FN(GenVfn_00002730_1, GT_LOAD_P(GenVt_00002730_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_33d091_00253854(frame.f_2c, value2);
  if (GT_LOAD_P(GenObj_sg2_b1_00002730_ptr, frame.f_2c[0]) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00493dd8);
    entry = 0;
  }
  else
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_00002730_ptr, frame.f_2c[0])->f_1c_ptr1);
  }
  if (entry == 0)
  {
    if (GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00002730_2, GT_LOAD_P(GenObj_sg2_b1_00002730_ptr, frame.f_2c[0])->f_18) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00493dbc);
      entry = 0;
    }
    else
    {
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00002730_2, GT_LOAD_P(GenObj_sg2_b1_00002730_ptr, frame.f_2c[0])->f_18)->f_c);
    }
  }
  gen_callee_3403e7_002579ec(frame.f_2c);
  if ((-1) < entry->f_0_s32)
  {
    if (state < 0)
    {
      word = 0;
      goto label_1;
    }
    if (entry->f_0_s32 <= state)
    {
      word = 0;
      goto label_1;
    }
  }
  word = 1;
  entry->f_0_s32 = state;
  label_1:
  state = entry->f_4;

  if (state2 < state)
  {
    entry->f_4 = state2;
  }
  result = 3;
  if (!word)
  {
    result = 0;
  }
  if (state2 < state)
  {
    result = result | 1;
  }
  gen_callee_be5e01_00281b1c(&frame.f_30, result);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_30);
  }
  gen_callee_3403e7_002579ec(&frame.f_30);
  return;
}
