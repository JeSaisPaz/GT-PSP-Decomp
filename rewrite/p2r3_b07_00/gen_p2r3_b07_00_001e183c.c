/* GT PSP EBOOT 0x001e183c - leaf helper */
#include "p2r3_b07_00.h"
void *gen_p2r3_b07_00_001e183c(Arg0Object_0dbd18 *value, s32 value2)
{
  Frame_001e183c frame;
  s16 word;
  s16 data_word;
  LocalView_p2r3_b07_00_001e183c_tmp *aux_ptr;
  s32 field_value;
  LocalView_p2r3_b07_00_001e183c_tmp3 *object_ptr;
  float value_f;
  float scale_f;
  LocalView_p2r3_b07_00_001e183c_tmp *result;
  if ((value->u32_150 & 8) == 0)
  {
    label_1:
    value_f = 0.0f;

    scale_f = 1.0f;
  }
  else
  {
    word = value->s16_120;
    data_word = value->s16_122;
    if (value->f32_164 <= 0.0f)
      goto label_1;
    scale_f = (float) FUN_001e0e3c(value);
    value_f = (float) FUN_001e0e28(value);
    scale_f = GenDivF(scale_f, value_f);
    value_f = (float) FUN_001e16d4(value);
    value_f = GenAddF(GenMulF(value_f, value->f32_140), (float) (((s32) word) + ((s32) data_word)));
  }
  object_ptr = GT_LOAD_P(LocalView_p2r3_b07_00_001e183c_tmp3, value->ptr_190);
  if ((object_ptr == 0) || (value2 != value->s32_19c))
  {
    object_ptr = FUN_001e1814(value, value2);
    object_ptr = GT_LOAD_P(LocalView_p2r3_b07_00_001e183c_tmp3, object_ptr->ptr_c);
    if (object_ptr != 0)
      goto label_2;
  }
  else
  {
    label_2:
    if (object_ptr != 0)
      goto label_3;

  }
  object_ptr = GT_LOAD_P(LocalView_p2r3_b07_00_001e183c_tmp3, value->ptr_15c);
  if (object_ptr == 0)
  {
    return 0;
  }
  label_3:
  result = (LocalView_p2r3_b07_00_001e183c_tmp *) FUN_014b_001e1814(value, value2);

  frame.slot_3c = GenMulF(scale_f, result->f32_18);
  frame.slot_38 = GenAddF(GenMulF(scale_f, result->f32_14), 0.0f);
  frame.slot_40 = GenMulF(scale_f, result->f32_1c);
  frame.slot_34 = GenAddF(value_f, GenMulF(scale_f, GenSubF(result->f32_10, value_f)));
  FUN_4c11_001669c4(object_ptr, &frame.slot_34, &frame.slot_38, &frame.slot_3c, &frame.slot_40);
  result = (LocalView_p2r3_b07_00_001e183c_tmp *) FUN_014b_001e1814(value, value2);
  if ((result->u32_20 & 0x10000) == 0)
  {
    field_value = 0;
  }
  else
  {
    field_value = 1;
    if ((result->u32_20 & 0x20000) == 0)
    {
      field_value = 0;
    }
  }
  object_ptr->u32_e0 = (object_ptr->u32_e0 & 0xffffbfff) | (field_value << 0xe);
  result = (LocalView_p2r3_b07_00_001e183c_tmp *) FUN_014b_001e1814(value, value2);
  FUN_001647d8(object_ptr, (result->u32_20 & 0xfffff) >> 0x13);
  result = (LocalView_p2r3_b07_00_001e183c_tmp *) FUN_014b_001e1814(value, value2);
  FUN_00164850(object_ptr, (result->u32_20 & 0x1fffff) >> 0x14);
  return object_ptr;
}
