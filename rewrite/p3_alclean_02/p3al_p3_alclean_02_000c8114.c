/* GT PSP EBOOT 0x000c8114 - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_000c8114(Arg0Object_a2890d *value, u32 value2)
{
  u8 *value_bytes = (u8 *) value;
  Frame_000c8114 frame;
  LocalView_p3_alclean_02_000c8114_ptr *object_ptr;
  s32 offset;
  s32 delta;
  LocalView_p3_alclean_02_000c8114_ptr2 *item_ptr;
  LocalView_p3_alclean_02_000c8114_ptr3 *node_ptr;
  s32 word;
  s32 distance;
  s32 stride;
  u32 result;
  u32 data_word;
  u32 call_result;
  u32 field_value;
  float value_f;
  float scale_f;
  float ratio_f;
  u32 raw_word;
  object_ptr = FUN_002ee6f0(value2);
  frame.slot_1d0 = object_ptr->u32_0;
  frame.slot_1cc = object_ptr->u32_4;
  frame.slot_1c8 = object_ptr->u32_8;
  frame.slot_1c4 = 0x3f800000;
  if (((value->u8_28 != '\0') && ((-1) < value->s32_2c)) && (value->s32_30 != (-1)))
  {
    scale_f = 1.0f;
    FUN_002f7ef4();
    FUN_0035311c(0x481);
    FUN_00350fb8(100);
    FUN_00350fb8(0x78);
    FUN_00350fb8(0x6c);
    FUN_00354874(0x70);
    FUN_003547a8(5);
    FUN_00354a74(0);
    FUN_00354ad0(1, 1, 1, 1);
    FUN_00350fb8(0x6d);
    FUN_00354874(0x8002);
    FUN_00354874(0x6f);
    FUN_0035477c(0, 6);
    FUN_003544d0(0x400, 0x302, 0x303);
    GT_STORE_P(frame.slot_60 , (void *) (&value->u32_b50));
    distance = 0;
    FUN_00353104(0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000);
    stride = 0;
    raw_word = 0x3ebc0000;
    FUN_003530fc(0, 0, 0, 0);
    FUN_00350fb8(2);
    GT_STORE_P(frame.slot_5c , (LocalView_p3_alclean_02_000c8114_ptr2 *) FUN_6e44_003510e0(0x880));
    FUN_00352a00(0);
    do
    {
      object_ptr = (void *) frame.slot_c8;
      offset = GT_LOAD_P(LocalView_p3_alclean_02_NestedView_000c8114_1, frame.slot_60)->u32_0 + stride;
      if (0x23 < offset)
      {
        offset = offset + (-0x24);
      }
      item_ptr = (void *) (((u8 *) (((void *) value) + (offset * 0x24))) + 0x640);
      word = offset + 1;
      if (0x23 < (offset + 1))
      {
        word = offset + (-0x23);
      }
      node_ptr = (void *) item_ptr;
      do
      {
        result = node_ptr->u32_4;
        call_result = node_ptr->u32_8;
        object_ptr->u32_0 = node_ptr->u32_0;
        object_ptr->u32_4 = result;
        object_ptr->u32_8 = call_result;
        object_ptr = ((void *) object_ptr) + 0xc;
        node_ptr = ((void *) node_ptr) + 0xc;
      }
      while (((void *) (&frame.slot_b0)) != object_ptr);
      frame.slot_a8 = item_ptr->u32_20;
      frame.slot_b0 = item_ptr->u32_18;
      value_f = (float) item_ptr->f32_1c;
      node_ptr = (void *) (((u8 *) (((void *) value) + (word * 0x24))) + 0x640);
      item_ptr = (void *) frame.slot_ec;
      object_ptr = (void *) node_ptr;
      frame.slot_ac = value_f;
      do
      {
        result = object_ptr->u32_4;
        call_result = object_ptr->u32_8;
        item_ptr->u32_0 = object_ptr->u32_0;
        item_ptr->u32_4 = result;
        item_ptr->u32_8 = call_result;
        item_ptr = (void *) (&item_ptr->u32_c);
        object_ptr = (LocalView_p3_alclean_02_000c8114_ptr *) (((u8 *) object_ptr) + 12);
      }
      while (((void *) (&frame.slot_d4)) != item_ptr);
      frame.slot_cc = node_ptr->u32_20;
      frame.slot_d4 = node_ptr->u32_18;
      ratio_f = (float) node_ptr->f32_1c;
      node_ptr = (void *) ((value_bytes + (offset * 0x24)) + 0x640);
      item_ptr = (void *) frame.slot_110;
      object_ptr = (void *) node_ptr;
      frame.slot_d0 = ratio_f;
      do
      {
        result = object_ptr->u32_4;
        call_result = object_ptr->u32_8;
        item_ptr->u32_0 = object_ptr->u32_0;
        item_ptr->u32_4 = result;
        item_ptr->u32_8 = call_result;
        item_ptr = (LocalView_p3_alclean_02_000c8114_ptr2 *) (((u8 *) item_ptr) + 12);
        object_ptr = (LocalView_p3_alclean_02_000c8114_ptr *) (((u8 *) object_ptr) + 12);
      }
      while (((void *) (&frame.slot_f8)) != item_ptr);
      result = node_ptr->u32_20;
      frame.slot_f8 = node_ptr->u32_18;
      frame.slot_f4 = node_ptr->f32_1c;
      frame.slot_1dc = 0;
      frame.slot_1d8 = 0;
      frame.slot_1e0 = scale_f;
      frame.slot_1d4 = result;
      frame.slot_f0 = result;
      FUN_f959_003466a0(GenSubF(scale_f, value_f), &frame.slot_1e0);
      frame.slot_1f0 = 0x3e000000;
      frame.slot_1e8 = 0x3f7f0000;
      frame.slot_1ec = raw_word;
      frame.slot_1e4 = result;
      FUN_003466a0(value_f, &frame.slot_1f0);
      frame.slot_1c0 = frame.slot_1e0;
      frame.slot_1bc = frame.slot_1dc;
      frame.slot_1b8 = frame.slot_1d8;
      frame.slot_1b4 = frame.slot_1d4;
      FUN_00346890(&frame.slot_1c0, &frame.slot_1c0, &frame.slot_1f0);
      frame.slot_1fc = 0;
      frame.slot_1f8 = 0;
      frame.slot_200 = scale_f;
      frame.slot_1f4 = result;
      FUN_f959_003466a0(GenSubF(scale_f, ratio_f), &frame.slot_200);
      frame.slot_210 = 0x3e000000;
      frame.slot_208 = 0x3f7f0000;
      frame.slot_20c = raw_word;
      frame.slot_204 = result;
      FUN_003466a0(ratio_f, &frame.slot_210);
      frame.slot_1b0 = frame.slot_200;
      frame.slot_1ac = frame.slot_1fc;
      frame.slot_1a8 = frame.slot_1f8;
      frame.slot_1a4 = frame.slot_1f4;
      FUN_00346890(&frame.slot_1b0, &frame.slot_1b0, &frame.slot_210);
      frame.slot_1b4 = result;
      frame.slot_1a4 = result;
      result = FUN_000c753c(&frame.slot_1c0);
      call_result = FUN_000c753c(&frame.slot_1b0);
      for (delta = 3; delta != 0; delta = delta + (-1))
      {
      }

      node_ptr = (void *) ((value_bytes + (offset * 0x24)) + 0x640);
      item_ptr = (void *) frame.slot_134;
      object_ptr = (void *) node_ptr;
      do
      {
        data_word = object_ptr->u32_4;
        field_value = object_ptr->u32_8;
        item_ptr->u32_0 = object_ptr->u32_0;
        item_ptr->u32_4 = data_word;
        item_ptr->u32_8 = field_value;
        item_ptr = (LocalView_p3_alclean_02_000c8114_ptr2 *) (((u8 *) item_ptr) + 12);
        object_ptr = (LocalView_p3_alclean_02_000c8114_ptr *) (((u8 *) object_ptr) + 12);
      }
      while (((void *) (&frame.slot_11c)) != item_ptr);
      frame.slot_114 = node_ptr->u32_20;
      frame.slot_11c = node_ptr->u32_18;
      frame.slot_118 = node_ptr->f32_1c;
      FUN_000c7910(value, frame.slot_134, frame.slot_a4);
      item_ptr = (void *) ((((u8 *) value) + (offset * 0x24)) + 0x640);
      node_ptr = (void *) frame.slot_158;
      object_ptr = (void *) item_ptr;
      do
      {
        data_word = object_ptr->u32_4;
        field_value = object_ptr->u32_8;
        node_ptr->u32_0 = object_ptr->u32_0;
        node_ptr->u32_4 = data_word;
        node_ptr->u32_8 = field_value;
        node_ptr = (void *) (((u8 *) node_ptr) + 12);
        object_ptr = (void *) (((u8 *) object_ptr) + 12);
      }
      while (((void *) (&frame.slot_140)) != node_ptr);
      frame.slot_138 = item_ptr->u32_20;
      frame.slot_140 = item_ptr->u32_18;
      frame.slot_13c = item_ptr->f32_1c;
      FUN_000c7910(value, frame.slot_14c, frame.slot_94);
      node_ptr = (void *) ((((u8 *) value) + (word * 0x24)) + 0x640);
      item_ptr = (void *) frame.slot_17c;
      object_ptr = (void *) node_ptr;
      do
      {
        data_word = object_ptr->u32_4;
        field_value = object_ptr->u32_8;
        item_ptr->u32_0 = object_ptr->u32_0;
        item_ptr->u32_4 = data_word;
        item_ptr->u32_8 = field_value;
        item_ptr = (void *) (((u8 *) item_ptr) + 12);
        object_ptr = (void *) (((u8 *) object_ptr) + 12);
      }
      while (((void *) (&frame.slot_164)) != item_ptr);
      frame.slot_15c = node_ptr->u32_20;
      frame.slot_164 = node_ptr->u32_18;
      frame.slot_160 = node_ptr->f32_1c;
      FUN_000c7910(value, frame.slot_17c, frame.slot_84);
      item_ptr = (void *) ((((u8 *) value) + (word * 0x24)) + 0x640);
      node_ptr = (void *) frame.slot_1a0;
      object_ptr = (void *) item_ptr;
      do
      {
        data_word = object_ptr->u32_4;
        field_value = object_ptr->u32_8;
        node_ptr->u32_0 = object_ptr->u32_0;
        node_ptr->u32_4 = data_word;
        node_ptr->u32_8 = field_value;
        node_ptr = (void *) (((u8 *) node_ptr) + 12);
        object_ptr = (void *) (((u8 *) object_ptr) + 12);
      }
      while (((void *) (&frame.slot_188)) != node_ptr);
      frame.slot_180 = item_ptr->u32_20;
      frame.slot_188 = item_ptr->u32_18;
      frame.slot_184 = item_ptr->f32_1c;
      offset = 0;
      object_ptr = (void *) frame.slot_a4;
      FUN_000c7910(value, frame.slot_194, frame.slot_74);
      item_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_02_000c8114_ptr2, frame.slot_5c)) + (distance * 0x10));
      do
      {
        FUN_000c8058(value, &frame.slot_1d0, object_ptr);
        FUN_6c6e_003567f0(object_ptr, object_ptr);
        if (offset < 2)
        {
          data_word = object_ptr->u32_4;
          field_value = object_ptr->u32_8;
          item_ptr->u32_4 = object_ptr->u32_0;
          item_ptr->u32_8 = data_word;
          item_ptr->u32_c = field_value;
          item_ptr->u32_0 = result;
        }
        else
        {
          data_word = object_ptr->u32_4;
          field_value = object_ptr->u32_8;
          item_ptr->u32_4 = object_ptr->u32_0;
          item_ptr->u32_8 = data_word;
          item_ptr->u32_c = field_value;
          item_ptr->u32_0 = call_result;
        }
        distance = distance + 1;
        item_ptr = (void *) (((u8 *) item_ptr) + 16);
        offset = offset + 1;
        object_ptr = (void *) (((u8 *) object_ptr) + 16);
      }
      while (offset != 4);
      stride = stride + 1;
    }
    while (stride != 0x22);
    FUN_003529a0();
    FUN_00352510();
    FUN_003515f8(GT_LOAD_P(LocalView_p3_alclean_02_000c8114_ptr2, frame.slot_5c));
    FUN_003516a0(0, 0, 0x103, 0, 3, 0);
    FUN_00351588(4, distance);
    FUN_00352940();
    FUN_00350fb8(0x8002);
    FUN_00354a74(1);
    FUN_00354874(0x6d);
  }
  return;
}
