/* GT PSP EBOOT 0x00086d94 - leaf helper */
#include "p2r9g_b02_00.h"
void p2r9g_p2r9g_b02_00_00086d94(Arg0Object_3a5d15 *value, s32 value2, Arg2Object_9f1f91 *object3)
{
  Frame_00086d94 frame;
  u8 word;
  s32 state;
  u32 data_word;
  u8 *cursor;
  u32 field_value;
  u32 raw_word;
  u32 status;
  LocalView_p2r9g_b02_00_00086d94_ptr *object_ptr;
  u32 *aux_ptr;
  u32 mode;
  s32 offset;
  LocalView_p2r9g_b02_00_00086d94_ptr *item_ptr;
  u32 delta;
  u32 distance;
  if ((object3->u8_12 == '\0') && (object3->s16_14 < 2))
  {
    return;
  }
  cursor = ((void *) value) + (value2 * 0xa8);
  aux_ptr = (u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12b8)) + (u32) (__UINTPTR_TYPE__) cursor)));
  if (object3->u8_12 == '\0')
  {
    frame.slot_40 = object3->u8_13;
    distance = (u32) frame.slot_40;
    if (distance == 0)
      goto label_1;
  }
  else
  {
    frame.slot_40 = object3->u8_13;
    distance = 0x10;
  }
  delta = 0;
  object_ptr = (void *) aux_ptr;
  item_ptr = (void *) object3;
  do
  {
    status = object_ptr->u32_28;
    delta = delta + 1;
    mode = item_ptr->u32_28;
    state = FUN_00086998(value, status);
    if (state == 0)
    {
      data_word = object3->u32_18;
      label_2:
      field_value = object3->u32_1c;

      raw_word = item_ptr->u32_68;
      object_ptr->u32_28 = mode;
      object_ptr->u32_68 = raw_word;
      *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12d0)) + (u32) (__UINTPTR_TYPE__) cursor)))) = data_word;
      *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12d4)) + (u32) (__UINTPTR_TYPE__) cursor)))) = field_value;
    }
    else
      if ((mode != status) && (((u8) value->u8_1c35) != (mode < status)))
    {
      data_word = object3->u32_18;
      goto label_2;
    }
    item_ptr = ((void *) item_ptr) + 4;
    object_ptr = ((void *) object_ptr) + 4;
  }
  while (distance != delta);
  label_1:
  *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12d8)) + (u32) (__UINTPTR_TYPE__) cursor)))) = 0;

  *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12dc)) + (u32) (__UINTPTR_TYPE__) cursor)))) = 0;
  object_ptr = (void *) aux_ptr;
  do
  {
    offset = object_ptr->u32_28;
    object_ptr = ((void *) object_ptr) + 4;
    state = FUN_00086998(value, offset);
    if (state == 0)
      break;
    distance = *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12d8)) + (u32) (__UINTPTR_TYPE__) cursor))));
    delta = distance + offset;
    *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12d8)) + (u32) (__UINTPTR_TYPE__) cursor)))) = delta;
    *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12dc)) + (u32) (__UINTPTR_TYPE__) cursor)))) = ((u32) (delta < distance)) + (*((s32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12dc)) + (u32) (__UINTPTR_TYPE__) cursor)))));
  }
  while (((void *) (cursor + 0x12f8)) != object_ptr);
  data_word = object3->u32_4;
  field_value = object3->u32_8;
  raw_word = object3->u32_c;
  *aux_ptr = object3->u32_0;
  *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12bc)) + (u32) (__UINTPTR_TYPE__) cursor)))) = data_word;
  ((u8 *) ((__INTPTR_TYPE__) 0x12c9))[(__UINTPTR_TYPE__) cursor] = 1;
  *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12c0)) + (u32) (__UINTPTR_TYPE__) cursor)))) = field_value;
  ((u8 *) ((__INTPTR_TYPE__) 0x12cb))[(__UINTPTR_TYPE__) cursor] = frame.slot_40;
  ((u8 *) ((__INTPTR_TYPE__) 0x12ca))[(__UINTPTR_TYPE__) cursor] = 1;
  *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12c4)) + (u32) (__UINTPTR_TYPE__) cursor)))) = raw_word;
  word = object3->u8_10;
  *((u16 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) 0x12cc)) + (u32) (__UINTPTR_TYPE__) cursor)))) = 0;
  ((u8 *) ((__INTPTR_TYPE__) 0x12c8))[(__UINTPTR_TYPE__) cursor] = word;
  return;
}
