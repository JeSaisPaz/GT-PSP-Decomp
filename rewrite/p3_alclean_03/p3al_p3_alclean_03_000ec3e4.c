/* GT PSP EBOOT 0x000ec3e4 - leaf helper */
#include "p3_alclean_03.h"
void p3al_p3_alclean_03_000ec3e4(Arg0Object_0f8244 *object, void *value2, u32 value3, u32 value4, u32 value5, float fvalue6)
{
  u8 *object_bytes = (u8 *) object;
  Frame_000ec3e4 frame;
  u32 result;
  s32 offset;
  LocalView_p3_alclean_03_000ec3e4_tmp3 *object_ptr;
  u32 delta;
  LocalView_p3_alclean_03_000ec3e4_ptr *item_ptr;
  u32 call_result;
  item_ptr = (void *) (&object->ptr_cc);
  result = GT_LOAD_FN(Vcall_000ec3e4_1, GT_LOAD_P(Vtable_000ec3e4_object, object->ptr_0)->ptr_40)(object, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6);
  FUN_f1a2_00332018(value2, 0, result);
  frame.slot_30 = GT_LOAD_P(LocalView_p3_alclean_03_000ec3e4_ptr, object->ptr_cc)->u32_4;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_2c)[0], (void *) value2);
  FUN_003b4abc(frame.slot_2c, ((void *) object) + 0xc8);
  call_result = FUN_23e6_003b4abc(frame.slot_2c, object_bytes + 0xc9);
  FUN_2dd3_003b4abc(call_result, object_bytes + 0xca);
  FUN_003b4b14(frame.slot_2c, object_bytes + 0xcb);
  FUN_003b4ae8(frame.slot_2c, &frame.slot_30);
  if (frame.slot_30 != 0)
  {
    delta = 0;
    object_ptr = 0;
    do
    {
      delta = delta + 1;
      FUN_000ed268(((void *) object_ptr) + GT_LOAD_P(LocalView_p3_alclean_03_000ec3e4_tmp3, item_ptr->ptr_0)->s32_0, frame.slot_2c);
      object_ptr = ((void *) object_ptr) + 0x54;
    }
    while (delta < frame.slot_30);
    delta = 0;
    if (frame.slot_30 != 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p3_alclean_03_000ec3e4_tmp3, item_ptr->ptr_0);
      while (1)
      {
        offset = delta * 8;
        delta = delta + 1;
        FUN_000ecf9c(object_ptr->s32_8 + offset, frame.slot_2c);
        if (frame.slot_30 <= delta)
          break;
        object_ptr = GT_LOAD_P(LocalView_p3_alclean_03_000ec3e4_tmp3, item_ptr->ptr_0);
      }

      delta = 0;
      if (frame.slot_30 != 0)
      {
        object_ptr = GT_LOAD_P(LocalView_p3_alclean_03_000ec3e4_tmp3, object->ptr_d4);
        while (1)
        {
          FUN_1250_003b4b14(frame.slot_2c, ((void *) object_ptr) + delta);
          delta = delta + 1;
          if (frame.slot_30 <= delta)
            break;
          object_ptr = GT_LOAD_P(LocalView_p3_alclean_03_000ec3e4_tmp3, object->ptr_d4);
        }

      }
    }
  }
  return;
}
