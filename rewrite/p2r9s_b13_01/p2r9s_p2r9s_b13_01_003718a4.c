/* GT PSP EBOOT 0x003718a4 - leaf helper */
#include "p2r9s_b13_01.h"
u64 p2r9s_p2r9s_b13_01_003718a4(u32 *object, u32 value2, u32 value3, u32 value4)
{
  Frame_003718a4 frame;
  u32 *aux_ptr;
  s32 state;
  u32 word;
  s32 status;
  u32 value;
  u32 data_word;
  LocalView_p2r9s_b13_01_003718a4_ptr2 *object_ptr;
  u32 *temp_ptr;
  LocalView_p2r9s_b13_01_003718a4_ptr4 *item_ptr;
  LocalView_p2r9s_b13_01_003718a4_ptr4 *node_ptr;
  u8 field_value;
  GT_STORE_P(frame.slot_80 , (void *) object);
  GT_STORE_P(frame.slot_70 , (void *) object);
  frame.slot_6c = value2;
  frame.slot_68 = value3;
  frame.slot_64 = value4;
  FUN_0037070c(frame.slot_1420, &field_value, gt_u32_from_ptr(__builtin_return_address(0)));
  temp_ptr = (void *) frame.slot_1420;
  aux_ptr = (u32 *) (((u8 *) frame.slot_1420) + 1256);
  do
  {
    item_ptr = (void *) aux_ptr;
    object_ptr = (void *) temp_ptr;
    word = object_ptr->u32_4;
    value = object_ptr->u32_8;
    data_word = object_ptr->u32_c;
    item_ptr->u32_0 = object_ptr->u32_0;
    temp_ptr = ((void *) object_ptr) + 0x10;
    item_ptr->u32_4 = word;
    item_ptr->u32_8 = value;
    item_ptr->u32_c = data_word;
    aux_ptr = &item_ptr->u32_10;
  }
  while (temp_ptr != ((u32 *) (((u8 *) frame.slot_1420) + 1248)));
  word = object_ptr->u32_14;
  item_ptr->u32_10 = *temp_ptr;
  item_ptr->u32_14 = word;
  state = FUN_0036f94c((u32 *) (((u8 *) frame.slot_1420) + 1256), frame.slot_a50);
  status = 5;
  if (state != 5)
  {
    label_1:
    if (state == 0)
    {
      if (GT_LOAD_FN(GenCode, frame.slot_a0) == 0)
        goto label_2;
      state = ((u32 (*)(u32, u32, u32, u32, void *, void *)) ((__INTPTR_TYPE__) (*GT_LOAD_FN(GenCode, frame.slot_a0))))(1, 1, GT_LOAD_P(LocalView_p2r9s_b13_01_003718a4_ptr2, frame.slot_80)->u32_0, ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_003718a4_ptr2, frame.slot_80))[1], GT_LOAD_P(LocalView_p2r9s_b13_01_003718a4_ptr2, frame.slot_80), (u32 *) (((u8 *) frame.slot_1420) + 1256));
      if (state != 6)
      {
        if (state != 8)
          goto label_3;
        goto label_2;
      }
      ((u32 *) GT_LOAD_P(LocalView_p2r9s_b13_01_003718a4_ptr2, frame.slot_80))[3] = 0;
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b13_01_003718a4_ptr2, frame.slot_80))[4], (void *) GT_LOAD_P(void, frame.slot_a68));
      temp_ptr = (void *) frame.slot_1420;
      aux_ptr = (u32 *) (((u8 *) frame.slot_1420) + 1256);
      do
      {
        node_ptr = (void *) aux_ptr;
        item_ptr = (void *) temp_ptr;
        word = item_ptr->u32_4;
        value = item_ptr->u32_8;
        data_word = item_ptr->u32_c;
        node_ptr->u32_0 = item_ptr->u32_0;
        temp_ptr = &item_ptr->u32_10;
        node_ptr->u32_4 = word;
        node_ptr->u32_8 = value;
        node_ptr->u32_c = data_word;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_003718a4_ptr2, frame.slot_80);
        aux_ptr = &node_ptr->u32_10;
      }
      while (temp_ptr != ((u32 *) (((u8 *) frame.slot_1420) + 1248)));
      word = item_ptr->u32_14;
      node_ptr->u32_10 = *temp_ptr;
      node_ptr->u32_14 = word;
      status = FUN_0037164c(object_ptr, (u32 *) (((u8 *) frame.slot_1420) + 1256));
      if (status == 7)
      {
        status = FUN_0036fd9c(frame.slot_1420, (u32 *) (((u8 *) frame.slot_1420) + 1256));
        state = status;
        goto label_4;
      }
    }
    else
    {
      label_3:
      status = 3;

    }

  }
  label_5:
  state = 0;

  label_4:
  return (((u64) state) << 32) | ((u32) status);

  label_2:
  FUN_1250_00371204((u32 *) (((u8 *) frame.slot_1420) + 1256), frame.slot_a50);

  state = FUN_0036f94c((u32 *) (((u8 *) frame.slot_1420) + 1256), frame.slot_a50);
  if (state == 5)
    goto label_6;
  goto label_1;
  label_6:
  status = 5;

  goto label_5;
}
