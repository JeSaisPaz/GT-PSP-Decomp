/* GT PSP EBOOT 0x002f58f0 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002f58f0(Arg0Object_3d0ec3 *value, s32 value2)
{
  Frame_002f58f0 frame;
  u16 result;
  u16 state;
  LocalView_p2r9g_b11_00_002f58f0_tmp *object_ptr;
  s32 offset;
  u8 *value_bytes = (u8 *) value;
  GT_STORE_P(frame.slot_18 , (void *) GT_LOAD_P(void, value->voidptr_8));
  frame.slot_14 = value->s32_6c;
  GT_STORE_P(frame.slot_20 , (void *) ((__INTPTR_TYPE__) (value_bytes - ((u8 *) GT_LOAD_P(void, frame.slot_18)))));
  frame.slot_1c = value2 - frame.slot_14;
  if (value2 == 0)
  {
    frame.slot_14 = 0;
    frame.slot_1c = 0;
  }
  GT_STORE_P(value->ptr_8 , (void *) ((void *) value));
  value->s32_6c = value2;
  FUN_0043d6dc(&frame.slot_20, ((void *) value) + 0x88, value->u16_2c);
  FUN_0043db64(&frame.slot_20, ((void *) value) + 0x90, value->u16_8e);
  FUN_0043d8a4(&frame.slot_20, ((void *) value) + 0x30, value->u16_10);
  FUN_0043db64(&frame.slot_20, ((void *) value) + 0x34, value->u16_12);
  FUN_0043da6c(&frame.slot_20, ((void *) value) + 0x38, value->u16_14);
  FUN_0043db64(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 0x3c), value->u16_16);
  if (value->s32_a8 == 0)
  {
    label_1:
    result = value->u16_1c;

  }
  else
  {
    FUN_0043d99c(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 0xa8));
    if (value->u16_14 != 0)
    {
      offset = 0;
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_a8);
      while (1)
      {
        FUN_0034f79c(GT_LOAD_P(void, frame.slot_20), (LocalView_p2r9g_b11_00_002f58f0_tmp *) (((u8 *) object_ptr) + (offset * 0x20)), frame.slot_1c, GT_LOAD_P(void, frame.slot_18), frame.slot_14);
        offset = offset + 1;
        if (((s32) ((u32) value->u16_14)) <= offset)
          break;
        object_ptr = (void *) GT_LOAD_P(void, value->voidptr_a8);
      }

      goto label_1;
    }
    result = value->u16_1c;
  }
  FUN_0043d514(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 0x44), result);
  FUN_0043d444(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 0x48));
  if (value->s32_48 != 0)
  {
    FUN_caf3_002f371c(value->s32_48, value2);
  }
  FUN_0043d3dc(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 0x4c));
  if (value->s32_4c == 0)
  {
    result = value->u16_1a;
  }
  else
  {
    FUN_002f89b4(value->s32_4c, value2);
    result = value->u16_1a;
  }
  FUN_0043dd00(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 0x50), result);
  FUN_0043dbe4(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 0x54), value->u16_2a);
  FUN_0043dc80(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 0x58), value->u16_1e);
  FUN_0043dc80(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 0x5c), value->u16_22);
  FUN_0043d76c(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 100));
  FUN_0043d1d4(&frame.slot_20, (Arg0Object_3d0ec3 *) (value_bytes + 0x68));
  FUN_0043d144(&frame.slot_20, ((Arg0Object_3d0ec3 *) ((void *) value + 0x78)), value->u16_26);
  FUN_0043d074(&frame.slot_20, ((Arg0Object_3d0ec3 *) ((void *) value + 0x84)));
  if (value->s32_84 == 0)
  {
    state = value->u16_c;
  }
  else
  {
    FUN_002f9484(GT_LOAD_P(void, value->voidptr_84), &frame.slot_20);
    state = value->u16_c;
  }
  if (state != 0)
  {
    FUN_0043d00c(&frame.slot_20, ((Arg0Object_3d0ec3 *) ((void *) value + 0x94)));
    if (value->s32_94 != 0)
    {
      FUN_0034f78c(GT_LOAD_P(void, frame.slot_20), value->s32_94, frame.slot_1c, GT_LOAD_P(void, frame.slot_18), frame.slot_14);
    }
  }
  FUN_0043cfa4(&frame.slot_20, ((Arg0Object_3d0ec3 *) ((void *) value + 0x9c)));
  FUN_0043db64(&frame.slot_20, ((Arg0Object_3d0ec3 *) ((void *) value + 0xa0)), value->u16_9a);
  FUN_0043cebc(&frame.slot_20, ((Arg0Object_3d0ec3 *) ((void *) value + 0xa4)), value->u16_28);
  object_ptr = (void *) GT_LOAD_P(Arg0Object_3d0ec3, value->ptr_68);
  if (object_ptr == 0)
  {
    GT_STORE_P(value->ptr_68 , (void *) (((Arg0Object_3d0ec3 *) ((void *) value + 0xb0))));
    goto label_2;
  }
  if (value->u16_20 == 0)
  {
    state = value->u16_1e;
    label_3:
    if ((state != 0) && ((object_ptr->s32_10 == 0) || (object_ptr->s32_14 == 0)))
      goto label_4;

  }
  else
  {
    if (object_ptr->s32_c != 0)
    {
      state = value->u16_1e;
      goto label_3;
    }
    label_4:
    FUN_002f3ff8(value, gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x68))));

    object_ptr = (void *) GT_LOAD_P(Arg0Object_3d0ec3, value->ptr_68);
  }
  FUN_002f53dc(value, object_ptr, 0, 0);
  label_2:
  GT_STORE_P(GT_LOAD_P(Arg0Object_3d0ec3, value->ptr_68)->ptr_0 , (void *) value);

  return;
}
