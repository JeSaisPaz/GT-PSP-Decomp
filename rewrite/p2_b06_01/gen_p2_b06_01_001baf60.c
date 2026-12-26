/* GT PSP EBOOT 0x001baf60 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001baf60(Arg0Object_88ac27 *value, Arg1Object_abd78e *object2)
{
  Frame_001baf60 frame;
  u8 word;
  s32 offset;
  LocalView_p2_b06_01_001baf60_ptr *object_ptr;
  float result;
  FUN_003304e0(((void *) value) + 0x2b0);
  if (GT_LOAD_P(LocalView_p2_b06_01_001baf60_ptr, value->ptr_264) != 0)
  {
    offset = GT_LOAD_FN(Vcall_001baf60_1, GT_LOAD_P(Vtable_001baf60_obj1, ((LocalView_p2_b06_01_001baf60_obj1 *) GT_LOAD_P(LocalView_p2_b06_01_001baf60_ptr, value->ptr_264))->ptr_0)->ptr_18)(((LocalView_p2_b06_01_001baf60_obj1 *) GT_LOAD_P(LocalView_p2_b06_01_001baf60_ptr, value->ptr_264)));
    if (offset != 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001baf60_ptr, value->ptr_264);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a1ea4);
        offset = 0;
      }
      else
      {
        (void) offset;
      }
      GT_LOAD_FN(Vcall_001baf60_2, GT_LOAD_P(Vtable_001baf60_ptr, object_ptr->ptr_0)->ptr_2c)(object_ptr);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001baf60_ptr, value->ptr_264);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a1ea4);
        offset = 0;
      }
      else
      {
        (void) offset;
      }
      GT_LOAD_FN(Vcall_001baf60_2, GT_LOAD_P(Vtable_001baf60_ptr, object_ptr->ptr_0)->ptr_34)(object_ptr);
      FUN_001baa78(value, &frame.slot_60, &frame.slot_5c, &frame.slot_58, frame.slot_54);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001baf60_ptr, value->ptr_264);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a1ea4);
        offset = 0;
      }
      else
      {
        (void) offset;
      }
      result = GT_LOAD_FN(Vcall_001baf60_3_f, GT_LOAD_P(Vtable_001baf60_ptr, object_ptr->ptr_0)->ptr_38)(object_ptr);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001baf60_ptr, value->ptr_264);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a1ea4);
      }
      frame.slot_44 = gt_fpu_bits(GT_LOAD_FN(Vcall_001baf60_3_f, GT_LOAD_P(Vtable_001baf60_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr));
      offset = 1;
      do
      {
        word = offset != 0;
        offset = offset + (-1);
      }
      while (word);
      offset = 1;
      do
      {
        word = offset != 0;
        offset = offset + (-1);
      }
      while (word);
      frame.slot_38 = GenAddF(frame.slot_60, frame.slot_58);
      frame.slot_34 = GenAddF(frame.slot_5c, frame.slot_54[0]);
      object2->u8_118 = 1;
      frame.slot_40 = frame.slot_60;
      frame.slot_3c = frame.slot_5c;
      frame.slot_54[1] = 0.0f;
      frame.slot_54[2] = 0.0f;
      frame.slot_54[3] = result;
      GT_LOAD_FN(Vcall_001baf60_2, GT_LOAD_P(Vtable_001baf60_object2, object2->ptr_0)->ptr_114)(object2);
      FUN_001a532c(object2, &frame.slot_40, (float *) (((u8 *) frame.slot_54) + 4));
      GT_LOAD_FN(Vcall_001baf60_2, GT_LOAD_P(Vtable_001baf60_object2, object2->ptr_0)->ptr_114)(object2);
      FUN_001a4c24(object2);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001baf60_ptr, value->ptr_264);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a1ea4);
        offset = 0;
      }
      else
      {
        (void) offset;
      }
      GT_LOAD_FN(Vcall_001baf60_2, GT_LOAD_P(Vtable_001baf60_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr);
      goto label_1;
    }
  }
  FUN_001dce68(value, object2);
  label_1:
  FUN_73c9_0033057c(((void *) value) + 0x2b0);

  return;
}
