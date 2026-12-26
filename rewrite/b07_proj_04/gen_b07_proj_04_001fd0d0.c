/* GT PSP EBOOT 0x001fd0d0 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fd0d0(Arg0Object_d69bc7 *value, Arg1Object_2edaf7 *object2)
{
  Frame_001fd0d0 frame;
  LocalView_b07_proj_04_001fd0d0_tmp *object_ptr;
  LocalView_b07_proj_04_001fd0d0_tmp2 *item_ptr;
  float value_f;
  float scale_f;
  s32 count;
  item_ptr = GT_LOAD_P(void, value->voidptr_10c);
  if (item_ptr != 0)
  {
    for (count = 3; count != 0; count = count + (-1))
    {
    }

    object_ptr = (void *) item_ptr;
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4b04);
      object_ptr = GT_LOAD_P(void, value->voidptr_10c);
    }
    scale_f = GenBitsF32((u32) item_ptr->u32_18);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4b04);
    }
    frame.slot_3c = object_ptr->u32_1c;
    frame.slot_50 = 0;
    frame.slot_4c = 0;
    frame.slot_44 = 0;
    frame.slot_38 = 0;
    frame.slot_48 = scale_f;
    frame.slot_40 = scale_f;
    frame.slot_34 = frame.slot_3c;
    scale_f = FUN_001a4b68(object2);
    value_f = FUN_001a4b80(object2);
    GT_LOAD_FN(Vcall_001fd0d0_1, GT_LOAD_P(Vtable_001fd0d0_object2, object2->ptr_0)->ptr_110)(object2, 2);
    object2->u8_118 = 1;
    object2->s32_11c = value->s32_10c;
    frame.slot_60 = 0x3f800000;
    frame.slot_54 = 0x3f800000;
    frame.slot_58 = 0x3f800000;
    frame.slot_5c = 0x3f800000;
    GT_LOAD_FN(Vcall_001fd0d0_2, GT_LOAD_P(Vtable_001fd0d0_object2, object2->ptr_0)->ptr_108)(object2, &frame.slot_60);
    FUN_82b0_001a5654(scale_f, value_f, 0, object2, &frame.slot_50, 0);
    FUN_001a4c24(object2);
    GT_LOAD_FN(Vcall_001fd0d0_3, GT_LOAD_P(Vtable_001fd0d0_object2, object2->ptr_0)->ptr_114)(object2);
  }
  return;
}
