/* GT PSP EBOOT 0x000ed3a4 - leaf helper */
#include "p3_alclean_03.h"
s32 p3al_p3_alclean_03_000ed3a4(Arg0Object_f120d3 *object, Arg1Object_4c7f52 *object2, u32 value3, s32 value4)
{
  Frame_000ed3a4 frame;
  u8 word;
  s32 offset;
  LocalView_p3_alclean_03_000ed3a4_ptr *object_ptr;
  s32 delta;
  u32 result;
  LocalView_p3_alclean_03_000ed3a4_tmp4 *item_ptr;
  s32 state;
  u8 call_result;
  float value_f;
  float scale_f;
  s32 status;
  FUN_000ed288(object);
  if (value4 == 0)
  {
    return 0;
  }
  item_ptr = GT_LOAD_P(LocalView_p3_alclean_03_000ed3a4_tmp4, object2->ptr_10);
  call_result = 0;
  if ((value4 - 1U) < 8)
  {
    call_result = *(((u8 *) (((void *) item_ptr) + ((s32) ((value4 - 1U) * 8)))) + 0x24);
  }
  offset = FUN_000eb910(gt_ptr_from_u32(object2->u32_18));
  if (offset == 0)
  {
    return object->u32_0;
  }
  if (item_ptr->s8_6b == '\0')
  {
    label_1:
    word = object->u8_4f;

    label_2:
    object->u8_4f = word | 2;

    goto label_3;
  }
  object_ptr = FUN_c601_000d8d90(object2->u32_0, value3);
  if (object_ptr == 0)
    goto label_4;
  offset = 0;
  status = GT_LOAD_FN(Vcall_000ed3a4_1, GT_LOAD_P(Vtable_000ed3a4_ptr, object_ptr->ptr_0)->ptr_8c)(object_ptr);
  if (0 < status)
  {
    delta = 0;
    do
    {
      state = delta + 1;
      delta = GT_LOAD_FN(Vcall_000ed3a4_2, GT_LOAD_P(Vtable_000ed3a4_ptr, object_ptr->ptr_0)->ptr_94)(object_ptr, delta);
      offset = offset + ((u32) (delta != 0));
      delta = state;
    }
    while (status != state);
  }
  if (status < 1)
    goto label_1;
  if (offset != status)
  {
    word = object->u8_4f;
    goto label_2;
  }
  object_ptr = GT_LOAD_P(LocalView_p3_alclean_03_000ed3a4_ptr, object2->ptr_4);
  value_f = (float) GT_LOAD_FN(Vcall_000ed3a4_3, GT_LOAD_P(Vtable_000ed3a4_ptr, object_ptr->ptr_0)->ptr_14)(object_ptr);
  scale_f = (float) object->f32_14;
  if (scale_f < GenMulF(value_f, 0.5f))
  {
    scale_f = GenAddF(scale_f, value_f);
  }
  status = GT_LOAD_FN(Vcall_000ed3a4_4, GT_LOAD_P(Vtable_000ed3a4_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr, frame.slot_40);
  if (status == 0)
  {
    word = object->u8_4f;
  }
  else
  {
    if (frame.slot_40[0] <= scale_f)
      goto label_1;
    word = object->u8_4f;
  }
  if ((word & 2) == 0)
  {
    label_4:
    word = object->u8_4f;

  }
  else
  {
    if (object->u8_50 == '\0')
    {
      result = FUN_000ed0bc(call_result, 100);
      FUN_000ed098(object, result, 5);
      goto label_4;
    }
    word = object->u8_4f;
  }
  object->u8_4f = word & 0xfd;
  label_3:
  return object->u32_0;

}
