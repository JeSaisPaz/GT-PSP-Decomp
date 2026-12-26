/* GT PSP EBOOT 0x00112d48 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00112d48(Arg0Object_b1fa48 *value, Arg1Object_09ff12 *value2, s32 value3, Arg3Object_87608e *object4, Arg4Object_130f48 *object5, u32 value6)
{
  Frame_00112d48 frame;
  s32 offset;
  LocalView_b04_course_r2_00_00112d48_fval *object_ptr;
  float value_f;
  FnPtr_00112d48_ptr word;
  void *aux_ptr;
  float scale_f;
  if (value3 == 0)
  {
    return;
  }
  if (object4 == 0)
  {
    return;
  }
  aux_ptr = ((void *) value) + 4;
  if (GT_LOAD_P(void, value2->voidptr_c) != 0)
  {
    offset = GT_LOAD_FN(Vcall_00112d48_1, GT_LOAD_P(Vtable_00112d48_obj1, ((LocalView_b04_course_r2_00_00112d48_obj1 *) GT_LOAD_P(void, value2->voidptr_c))->ptr_0)->ptr_8)(((LocalView_b04_course_r2_00_00112d48_obj1 *) GT_LOAD_P(void, value2->voidptr_c)), value2, gt_ptr_from_u32(value3), object4, object5, gt_ptr_from_u32(value6));
    if (value->u8_14 == '\0')
    {
      value_f = GenBitsF32((u32) value2->u32_c);
    }
    else
    {
      if (offset == value->s32_10)
      {
        offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00112d48_object4, object4->ptr_0);
        goto label_1;
      }
      value_f = GenBitsF32((u32) value2->u32_c);
    }
    FUN_00106f70(aux_ptr, gt_fpu_bits(value_f));
    value->u8_14 = 1;
    value->s32_10 = offset;
    FUN_00106ec4(aux_ptr);
  }
  offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00112d48_object4, object4->ptr_0);
  label_1:
  offset = GT_LOAD_FN(Vcall_00112d48_3, GT_LOAD_P(Vtable_00112d48_object4, object4->ptr_0)->ptr_6c)(object4, &frame.slot_30);

  object_ptr = FUN_00106f40(aux_ptr);
  if ((offset == 0) || (object_ptr == 0))
  {
    FUN_00106f48(aux_ptr, 0);
    value_f = value2->f32_1c;
  }
  else
  {
    scale_f = GenDivF(1.0f, (float) (offset + 1));
    frame.slot_30 = GenMulF(scale_f, GenAddF(frame.slot_30, object_ptr->f32_0));
    frame.slot_2c = GenMulF(scale_f, GenAddF(frame.slot_2c, object_ptr->f32_4));
    frame.slot_28 = GenMulF(scale_f, GenAddF(frame.slot_28, object_ptr->f32_8));
    FUN_6c6e_00106f48(aux_ptr, &frame.slot_30);
    value_f = value2->f32_1c;
  }
  FUN_00106ebc(value_f, aux_ptr);
  FUN_00106eb4(aux_ptr, value2->u32_c);
  if (object5 != 0)
  {
    FUN_00106f20(aux_ptr, &frame.slot_30);
    GT_LOAD_FN(Vcall_00112d48_2, GT_LOAD_P(Vtable_00112d48_object5, object5->ptr_0)->ptr_8)(object5, &frame.slot_30);
    word = GT_LOAD_FN(FnPtr_00112d48_ptr, GT_LOAD_P(Vtable_00112d48_object5, object5->ptr_0)->ptr_c);
    (*word)(object5, FUN_73c9_00106f40(aux_ptr));
  }
  return;
}
