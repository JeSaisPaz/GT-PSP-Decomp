/* GT PSP EBOOT 0x0009a01c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009a01c(GenObj_front_08_arg0_a6b814 *object, u32 value2, GenObj_front_08_arg2_2332a4 *object3, GenObj_front_08_arg3_993fb2 *object4, u32 value5_word, u32 value6, float fvalue7)
{
  u8 value5 = (u8) value5_word;
  GenFrame_0009a01c frame;
  s32 state;
  u32 result;
  s32 state2;
  u32 result2;
  u32 result3;
  u32 result4;
  float fvalue;
  float fvalue2;
  float fvalue3;
  state = GT_LOAD_FN(GenVfn_0009a01c_1, GT_LOAD_P(GenVt_0009a01c_object, object->f_0)->f_20)(object, gt_ptr_from_u32(value2), object3, object4, gt_ptr_from_u32(value5_word), gt_ptr_from_u32(value6), fvalue7);
  if (state == 0)
  {
    return;
  }
  state = GT_LOAD_FN(GenVfn_0009a01c_2, GT_LOAD_P(GenVt_0009a01c_object4, object4->f_0)->f_60)(object4, 0, 0, 0);
  result = GT_LOAD_FN(GenVfn_0009a01c_3, GT_LOAD_P(GenVt_0009a01c_object4, object4->f_0)->f_5c)(object4);
  state2 = GT_LOAD_FN(GenVfn_0009a01c_2, GT_LOAD_P(GenVt_0009a01c_object3, object3->f_0)->f_30)(object3, 0, 0, 0);
  if ((state2 != 0) && ((result & 0x800) == 0))
  {
    return;
  }
  result4 = 1;
  if (value5 != '\0')
  {
    result4 = result & 1;
  }
  if (((result & 0x400) == 0) || (value5 == '\0'))
  {
    GT_LOAD_FN(GenVfn_0009a01c_4, GT_LOAD_P(GenVt_0009a01c_object4, object4->f_0)->f_10)(object4, &frame.f_48);
    if ((state == 1) && ((state2 != 0) || ((state2 = GT_LOAD_FN(GenVfn_0009a01c_2, GT_LOAD_P(GenVt_0009a01c_object3, object3->f_0)->f_34)(object3, 0, 0, 0), state2 == 0))))
    {
      fvalue = 2.5f;
      fvalue3 = 0.05f;
      fvalue2 = 1.0f;
    }
    else
    {
      fvalue = 0.2f;
      fvalue3 = 0.2f;
      fvalue2 = 0.2f;
    }
    frame.f_58 = 0.0f;
    if (value5 == '\0')
    {
      frame.f_58 = 0.1f;
    }
    frame.f_54 = frame.f_48;
    frame.f_4c = frame.f_40;
    frame.f_50 = frame.f_44;
    frame.f_60 = frame.f_58;
    if (frame.f_58 <= fvalue2)
    {
      frame.f_60 = fvalue2;
    }
    frame.f_5c = frame.f_58;
    if (frame.f_58 <= fvalue3)
    {
      frame.f_5c = fvalue3;
    }
    if (frame.f_58 <= fvalue)
    {
      frame.f_58 = fvalue;
    }
    result2 = gen_callee_8b10ed_00099ee4(object3, &frame.f_54, &frame.f_60);
    result4 = (result2 ^ 1) & result4;
    if (value5 != '\0')
      goto label_1;
  }
  else
  {
    label_1:
    result3 = 0;

    if (state != 1)
      goto label_2;
    state = GT_LOAD_FN(GenVfn_0009a01c_2, GT_LOAD_P(GenVt_0009a01c_object3, object3->f_0)->f_fc)(object3, 0, 0, 0);
    result3 = 1;
    if (state != 0)
      goto label_2;
  }
  result3 = 0;
  label_2:
  gen_callee_488201_00096968(((void *) object) + 0x28, value2, object3, result3, value5, (result & 0x1f) >> 4, result4);

  return;
}
