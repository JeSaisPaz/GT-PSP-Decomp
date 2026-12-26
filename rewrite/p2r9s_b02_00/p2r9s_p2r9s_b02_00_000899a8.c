/* GT PSP EBOOT 0x000899a8 - leaf helper */
#include "p2r9s_b02_00.h"
void p2r9s_p2r9s_b02_00_000899a8(Arg0Object_8d76e5 *value, void *value2, Arg2Object_8f7689 *object3)
{
  Frame_000899a8 frame;
  u8 result;
  s8 state;
  u32 call_result;
  s16 offset;
  LocalView_p2r9s_b02_00_000899a8_tmp2 *object_ptr;
  LocalView_p2r9s_b02_00_000899a8_tmp3 *item_ptr;
  u32 limit;
  s32 count;
  LocalView_p2r9s_b02_00_000899a8_ptr *node_ptr;
  LocalView_p2r9s_b02_00_000899a8_ptr2 *record_ptr;
  LocalView_p2r9s_b02_00_000899a8_ptr3 *owner_ptr;
  s32 out_value;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_34);
  if (object_ptr != 0)
  {
    if (object_ptr->s8_1c34 == '\0')
    {
      state = object3->s8_5;
      goto label_1;
    }
    out_value = (s32) object3->s16_0;
    FUN_00086878(frame.slot_f0, ((u8 *) (((void *) object_ptr) + (out_value * 0xa8))) + 0xd78);
    frame.slot_dc = object3->s16_2;
    limit = (u32) frame.slot_dd;
    result = object3->s8_5 != '\0';
    frame.slot_dd = ((s8) object3->s16_4) + 1;
    if (result)
    {
      frame.slot_dd = 0;
    }
    frame.slot_df = 1;
    if (result)
    {
      frame.slot_d0 = object3->u32_8;
      frame.slot_cc = ((s32) frame.slot_d0) >> 0x1f;
    }
    if (limit != 0xffffffff)
    {
      count = 0;
      owner_ptr = (void *) frame.slot_c8;
      node_ptr = (void *) object3;
      record_ptr = (void *) object3;
      do
      {
        offset = node_ptr->s16_50;
        count = count + 1;
        owner_ptr->u32_0 = record_ptr->u32_10;
        record_ptr = ((void *) record_ptr) + 4;
        node_ptr = ((void *) node_ptr) + 2;
        owner_ptr->u32_40 = (s32) offset;
        owner_ptr = ((void *) owner_ptr) + 4;
      }
      while ((limit + 1) != ((u32) count));
    }
    frame.slot_de = result;
    object_ptr = (void *) FUN_000d6788(GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_4), out_value);
    if (result)
    {
      item_ptr = (LocalView_p2r9s_b02_00_000899a8_tmp3 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_34)) + (out_value * 0xa8));
      if (((u8 *) ((__INTPTR_TYPE__) 0x1029))[(__UINTPTR_TYPE__) item_ptr] == '\0')
      {
        label_2:
        FUN_00086878(((void *) item_ptr) + 0x1018, frame.slot_f0);

        FUN_00086f70(GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_34), frame.slot_f0);
        frame.slot_f8 = (s32) object3->s16_2;
      }
      else
      {
        limit = item_ptr->u32_103c;
        if ((item_ptr->u32_1038 == frame.slot_d0) && (limit == frame.slot_cc))
        {
          frame.slot_f8 = (s32) object3->s16_2;
        }
        else
        {
          state = '\0';
          if ((frame.slot_cc < limit) || ((frame.slot_cc == limit) && (frame.slot_d0 < item_ptr->u32_1038)))
          {
            state = '\x01';
          }
          if (GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_34)->s8_1c35 != state)
            goto label_2;
          frame.slot_f8 = (s32) object3->s16_2;
        }
      }
      GenStoreLE(&frame.slot_100, 0, 4, (u64) ((s32) object3->s16_0));
      GenStoreLE(&frame.slot_100, 4, 4, (u64) object3->s32_70);
      frame.slot_f8 = frame.slot_f8 + 1;
      call_result = FUN_000ce774(GT_LOAD_P(LocalView_p2r9s_b02_00_NestedView_000899a8_3, GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_4)->ptr_618), &frame.slot_100);
      object_ptr->u32_38 = call_result;
      FUN_000cc934(object_ptr, (s32) ((s8) object3->s16_4), object3->u32_70);
      FUN_000cc97c(object_ptr, object3->u32_8);
      call_result = object3->u32_70;
      object_ptr->u32_194 = call_result;
      object_ptr->u32_70 = call_result;
      item_ptr = (LocalView_p2r9s_b02_00_000899a8_tmp3 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_34)) + (out_value * 0x1b0));
      offset = item_ptr->s16_1562 + object3->s16_2;
      item_ptr->s16_1564 = offset;
      *((u32 *) ((((u8 *) item_ptr) + (0x1560 + (GenSrem(offset + (-1), 100) * 4))) + 0x1c)) = frame.slot_d0;
    }
    else
    {
      GenStoreLE(&frame.slot_100, 4, 4, (u64) object3->s32_70);
      frame.slot_f8 = (s32) object3->s16_2;
      GenStoreLE(&frame.slot_100, 0, 4, (u64) out_value);
      call_result = FUN_000ce6b4(GT_LOAD_P(LocalView_p2r9s_b02_00_NestedView_000899a8_3, GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_4)->ptr_618), &frame.slot_100, (s32) ((s8) object3->s16_4));
      object_ptr->u32_38 = call_result;
      FUN_000cc934(object_ptr, (s32) ((s8) object3->s16_4), object3->u32_70);
    }
    FUN_00086878((LocalView_p2r9s_b02_00_NestedView_000899a8_1 *) ((((u8 *) GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_34)) + (out_value * 0xa8)) + 0xd78), frame.slot_f0);
    FUN_00086d94(GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_34), out_value, frame.slot_f0);
    item_ptr = (void *) FUN_000d22fc(value2);
    if (item_ptr != 0)
    {
      state = object3->s8_5;
      goto label_1;
    }
    item_ptr = (void *) FUN_000d61c8(GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_4), out_value);
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      state = object3->s8_5;
      goto label_1;
    }
    frame.slot_100 = FUN_00088afc(value, out_value, result, 1);
    if (result)
    {
      call_result = GT_LOAD_P(LocalView_p2r9s_b02_00_NestedView_000899a8_3, GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_4)->ptr_618)->u32_20c;
    }
    else
    {
      call_result = *((u32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b02_00_NestedView_000899a8_3, GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp3, value->ptr_4)->ptr_618)) + (object_ptr->s32_2c * 0xc)));
    }
    frame.slot_40 = frame.slot_100;
    object_ptr = (void *) FUN_00114438(GT_LOAD_P(LocalView_p2r9s_b02_00_000899a8_tmp2, value->ptr_8), call_result, 0);
    if (object_ptr == 0)
    {
      state = object3->s8_5;
      goto label_1;
    }
    if (((u32) GenLoadLE(&frame.slot_100, 4, 4)) != 0)
    {
      state = object3->s8_5;
      goto label_1;
    }
    FUN_0008724c(value, 0, 0, &frame.slot_100);
  }
  state = object3->s8_5;
  label_1:
  if (state != '\0')
  {
    FUN_0008f6dc(GT_LOAD_P(u32, value->ptr_18));
  }

  return;
}
