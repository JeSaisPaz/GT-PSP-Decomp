/* GT PSP EBOOT 0x004508c4 - leaf helper */
#include "r8u_t24.h"

void r8u_t24_004508c4(GenObj_t24_arg0_4ccaa4 *value, GenObj_t24_arg1_733e41 *object2)
{
  u8 word;
  u32 state;
  u32 result;
  s32 state2;
  state2 = 0;
  state = gen_callee_003582b0(gen_arrs32_0056e1d4);
  if ((GT_LOAD_P(GenObj_t24_GenObjNest_004508c4_1, object2->f_0)->f_8 <= state) || (GT_LOAD_P(s32, GT_LOAD_P(GenObj_t24_GenObjNest_004508c4_1, object2->f_0)->f_4)[state] == 0))
  {
    word = 0;
  }
  else
  {
    word = 1;
  }
  if (word)
  {
    result = gen_callee_00360c80(object2);
    value->f_7c = result;
  }
  else
  {
    value->f_7c = 0;
  }
  state = gen_callee_003582b0(gen_arrs32_0057347c);
  if ((GT_LOAD_P(GenObj_t24_GenObjNest_004508c4_1, object2->f_0)->f_8 <= state) || (GT_LOAD_P(s32, GT_LOAD_P(GenObj_t24_GenObjNest_004508c4_1, object2->f_0)->f_4)[state] == 0))
  {
    word = 0;
  }
  else
  {
    word = 1;
  }
  if (word)
  {
    state = gen_callee_003582b0(gen_arrs32_0057347c);
    if ((GT_LOAD_P(GenObj_t24_GenObjNest_004508c4_1, object2->f_0)->f_8 <= state) || ((state2 = GT_LOAD_P(s32, GT_LOAD_P(GenObj_t24_GenObjNest_004508c4_1, object2->f_0)->f_4)[state]), state2 == 0))
      goto label_1;
    value->f_80 = state2;
  }
  else
  {
    value->f_80_u32 = 0;
  }
  state = gen_callee_003582b0(gen_arrs32_00573480);
  if (state < GT_LOAD_P(GenObj_t24_GenObjNest_004508c4_1, object2->f_0)->f_8)
  {
    if (GT_LOAD_P(s32, GT_LOAD_P(GenObj_t24_GenObjNest_004508c4_1, object2->f_0)->f_4)[state] != 0)
    {
      word = 1;
    }
    else
    {
      word = 0;
    }
  }
  else
  {
    word = 0;
  }
  if (word)
  {
    state = gen_callee_003582b0(gen_arrs32_00573480);
    if ((GT_LOAD_P(GenObj_t24_GenObjNest_004508c4_1, object2->f_0)->f_8 <= state) || ((state2 = GT_LOAD_P(s32, GT_LOAD_P(GenObj_t24_GenObjNest_004508c4_1, object2->f_0)->f_4)[state]), state2 == 0))
    {
      label_1:
      gen_callee_003569fc();
    }
    value->f_84 = state2;
  }
  else
  {
    value->f_84_u32 = 0;
  }
  return;
}
