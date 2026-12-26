/* GT PSP EBOOT 0x0011f0a4 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011f0a4(Arg0Object_183eb5 *value, Arg1Object_2da19d *value2)
{
  Frame_0011f0a4 frame;
  LocalView_b04_course_02_0011f0a4_tmp *object_ptr;
  u32 word;
  LocalView_b04_course_02_0011f0a4_tmp3 *item_ptr;
  void *aux_ptr;
  u32 result;
  float value_f;
  aux_ptr = ((void *) value2) + 0x140;
  frame.slot_8c = 0;
  frame.slot_88 = 0;
  if ((value->u32_c & 1) != 0)
  {
    frame.slot_8c = GT_LOAD_P(LocalView_b04_course_02_0011f0a4_tmp, value->ptr_10)->u32_4;
    frame.slot_88 = GT_LOAD_P(LocalView_b04_course_02_0011f0a4_tmp, value->ptr_10)->u32_8;
  }
  frame.slot_40 = 0;
  if ((value->u32_c & 2) != 0)
  {
    frame.slot_40 = GT_LOAD_P(LocalView_b04_course_02_0011f0a4_tmp, value->ptr_10)->u32_0;
  }
  frame.slot_38 = frame.slot_88;
  frame.slot_3c = frame.slot_8c;
  frame.slot_70 = 0x3f800000;
  frame.slot_60 = 0;
  frame.slot_50 = 0;
  frame.slot_6c = 0;
  frame.slot_5c = 0x3f800000;
  frame.slot_4c = 0;
  frame.slot_68 = 0;
  frame.slot_58 = 0;
  frame.slot_48 = 0x3f800000;
  frame.slot_64 = 0;
  frame.slot_54 = 0;
  frame.slot_44 = 0;
  frame.slot_34 = 0x3f800000;
  FUN_0034a9d4(aux_ptr, &frame.slot_70);
  item_ptr = GT_LOAD_P(LocalView_b04_course_02_0011f0a4_tmp3, value->ptr_8);
  if (item_ptr->s32_1fc == 1)
  {
    frame.slot_3c = 0x3e851eb8;
    frame.slot_38 = 0x40266666;
    frame.slot_34 = 0x3f800000;
    frame.slot_70 = 0x3f800000;
    frame.slot_60 = 0;
    frame.slot_50 = 0;
    frame.slot_40 = 0;
    frame.slot_6c = 0;
    frame.slot_5c = 0x3f800000;
    frame.slot_4c = 0;
    frame.slot_68 = 0;
    frame.slot_58 = 0;
    frame.slot_48 = 0x3f800000;
    frame.slot_64 = 0;
    frame.slot_54 = 0;
    frame.slot_44 = 0;
    FUN_0034a9d4(aux_ptr, &frame.slot_70);
    item_ptr = GT_LOAD_P(LocalView_b04_course_02_0011f0a4_tmp3, value->ptr_8);
    object_ptr = GT_LOAD_P(LocalView_b04_course_02_0011f0a4_tmp, value->ptr_10);
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_b04_course_02_0011f0a4_tmp, value->ptr_10);
  }
  frame.slot_84 = object_ptr->f32_c;
  result = object_ptr->u32_14;
  if (item_ptr->s32_1fc == 1)
  {
    frame.slot_84 = -0.04f;
    word = value->u32_c;
  }
  else
  {
    word = value->u32_c;
  }
  if (((word & 0x10) != 0) && (item_ptr->s8_24c != '\0'))
  {
    frame.slot_84 = GenNegF(frame.slot_84);
  }
  if ((word & 4) != 0)
  {
    FUN_0034b3b0(gt_fpu_from_bits(object_ptr->u32_10), aux_ptr);
    FUN_0034b2e4(frame.slot_84, aux_ptr);
    FUN_0034b47c(gt_fpu_from_bits(result), aux_ptr);
    word = value->u32_c;
  }
  if ((word & 8) != 0)
  {
    FUN_0034b2e4(frame.slot_84, aux_ptr);
    word = value->u32_c;
  }
  if ((word & 0x20) != 0)
  {
    value_f = (float) fn_str_hbinaryreader_f465_00361f0c(GenDivF(1.0f, GT_LOAD_P(LocalView_b04_course_02_0011f0a4_tmp, value->ptr_10)->f32_18), value2);
    value2->f32_70 = GenMulF(GenAddF(value_f, value_f), 57.29578f);
  }
  FUN_0034a9d4(value2, aux_ptr);
  return;
}
