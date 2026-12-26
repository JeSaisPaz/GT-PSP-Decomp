/* GT PSP EBOOT 0x0010bc28 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010bc28(float value_float, Arg1Object_3eff11 *value2, void *value3, u32 value4, Arg4Object_afacf3 *object5)
{
  u32 value = gt_fpu_bits(value_float);
  s8 word;
  LocalView_b04_course_r2_00_0010bc28_ptr *object_ptr;
  s32 state;
  u32 result;
  u32 call_result;
  (void) value4;
  object_ptr = (void *) GT_LOAD_FN(Vcall_0010bc28_1, GT_LOAD_P(Vtable_0010bc28_object5, object5->ptr_0)->ptr_c)(object5, 0, 0, object5, value_float);
  if ((object_ptr == 0) || ((state = GT_LOAD_FN(Vcall_0010bc28_2, GT_LOAD_P(Vtable_0010bc28_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr), state < 1)))
  {
    object_ptr = 0;
  }
  else
  {
    object_ptr = (void *) GT_LOAD_FN(Vcall_0010bc28_3, GT_LOAD_P(Vtable_0010bc28_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0);
  }
  FUN_0010bad0(value2, value3, object_ptr, value_float);
  state = GT_LOAD_FN(Vcall_0010bc28_2, GT_LOAD_P(Vtable_0010bc28_ptr, object_ptr->ptr_0)->ptr_60)(object_ptr);
  result = 2;
  if (state != 1)
  {
    result = 0;
  }
  FUN_002b4774(value3, result);
  word = value2->s8_28;
  object_ptr = (void *) GT_LOAD_FN(Vcall_0010bc28_4, GT_LOAD_P(Vtable_0010bc28_ptr, object_ptr->ptr_0)->ptr_74)(object_ptr);
  state = GT_LOAD_FN(Vcall_0010bc28_2, GT_LOAD_P(Vtable_0010bc28_ptr, object_ptr->ptr_0)->ptr_18)(object_ptr);
  result = 0x40000000;
  if (state == 0)
  {
    call_result = 0x41f00000;
    state = GT_LOAD_FN(Vcall_0010bc28_5, GT_LOAD_P(Vtable_0010bc28_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 2.0f);
    if (state == 0)
    {
      state = GT_LOAD_FN(Vcall_0010bc28_2, GT_LOAD_P(Vtable_0010bc28_ptr, object_ptr->ptr_0)->ptr_20)(object_ptr);
      result = 0x3f800000;
      if (state == 0)
        goto label_1;
    }
    result = 0x3fc00000;
  }
  call_result = 0x41200000;
  label_1:
  FUN_002b4970(GenBitsF32(result), value3, word);

  FUN_002b4768(gt_fpu_from_bits(call_result), value3);
  return;
}
