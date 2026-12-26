/* GT PSP EBOOT 0x00096b88 - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_00096b88(Arg0Object_8ef153 *object, u32 value2, void *value3)
{
  Frame_00096b88 frame;
  LocalView_p3_alclean_02_00096b88_ptr *object_ptr;
  LocalView_p3_alclean_02_00096b88_ptr2 *item_ptr;
  float value_f;
  float scale_f;
  object_ptr = (void *) GT_LOAD_FN(Vcall_00096b88_1, GT_LOAD_P(Vtable_00096b88_object, object->ptr_0)->ptr_44)(object, gt_ptr_from_u32(value2), value3);
  item_ptr = (void *) GT_LOAD_FN(Vcall_00096b88_2, GT_LOAD_P(Vtable_00096b88_object, object->ptr_0)->ptr_40)(object, value2);
  if (object_ptr == 0)
  {
    return;
  }
  if (item_ptr == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_00096b88_3, GT_LOAD_P(Vtable_00096b88_ptr, object_ptr->ptr_0)->ptr_18)(object_ptr, &frame.slot_40);
  if ((value3 != 0) && ((scale_f = *((float *) (((((((s32) value2) < 2) ^ 1) * 4) + value3) + 0x58)), scale_f != 0.0f)))
  {
    value_f = (float) GT_LOAD_FN(Vcall_00096b88_4, GT_LOAD_P(Vtable_00096b88_ptr2, item_ptr->ptr_0)->ptr_2c)(item_ptr);
    scale_f = GenSubF(scale_f, value_f);
    if (scale_f < frame.slot_3c)
    {
      frame.slot_3c = scale_f;
    }
  }
  FUN_00352364(gt_fpu_from_bits(frame.slot_40), frame.slot_3c, gt_fpu_from_bits(frame.slot_38));
  scale_f = (float) GT_LOAD_FN(Vcall_00096b88_4, GT_LOAD_P(Vtable_00096b88_ptr, object_ptr->ptr_0)->ptr_14)(object_ptr);
  FUN_0035206c(GenMulF(scale_f, 57.295776f));
  scale_f = (float) GT_LOAD_FN(Vcall_00096b88_4, GT_LOAD_P(Vtable_00096b88_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr);
  value_f = -1.0f;
  if ((value2 & 1) == 0)
  {
    value_f = 1.0f;
  }
  FUN_00351fb0(GenMulF(GenMulF(value_f, scale_f), 57.295776f));
  scale_f = (float) GT_LOAD_FN(Vcall_00096b88_4, GT_LOAD_P(Vtable_00096b88_ptr2, item_ptr->ptr_0)->ptr_28)(item_ptr);
  value_f = 0.5f;
  if ((value2 & 1) == 0)
  {
    value_f = -0.5f;
  }
  FUN_2602_00352364(GenMulF(value_f, scale_f), 0.0f, 0.0f);
  return;
}
