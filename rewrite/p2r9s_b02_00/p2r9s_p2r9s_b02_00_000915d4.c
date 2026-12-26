/* GT PSP EBOOT 0x000915d4 - leaf helper */
#include "p2r9s_b02_00.h"
u32 p2r9s_p2r9s_b02_00_000915d4(Arg0Object_d63f03 *value, Arg1Object_682bb4 *object2)
{
  Frame_000915d4 frame;
  s8 *aux_ptr;
  u8 word;
  void *temp_ptr;
  void *call_ptr;
  u32 offset;
  LocalView_p2r9s_b02_00_000915d4_tmp4 *object_ptr;
  LocalView_p2r9s_b02_00_000915d4_ptr2 *item_ptr;
  void *data_ptr;
  void *work_ptr;
  if (value->u8_18 != '\0')
  {
    return 0;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_000915d4_tmp4, value->ptr_1c);
  FUN_001274b0(&frame.slot_40, object_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) ((s32) object_ptr->s16_4));
  if (((s32) ((__INTPTR_TYPE__) work_ptr)) < (-((s32) ((__INTPTR_TYPE__) work_ptr))))
  {
    temp_ptr = (void *) ((__INTPTR_TYPE__) (-((s32) ((__INTPTR_TYPE__) work_ptr))));
  }
  else
  {
    temp_ptr = work_ptr;
  }
  GT_STORE_P(object_ptr->ptr_40 , (void *) work_ptr);
  if (0xf < ((s32) (__INTPTR_TYPE__) temp_ptr))
  {
    work_ptr = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) work_ptr)) * 2) - ((s32) object_ptr->s16_24)));
    word = 0x1000 < ((s32) (__INTPTR_TYPE__) work_ptr);
    if (((s32) (__INTPTR_TYPE__) work_ptr) < (-0x1000))
    {
      work_ptr = (void *) ((__INTPTR_TYPE__) (-0x1000));
    }
    if (word)
    {
      work_ptr = (void *) ((__INTPTR_TYPE__) 0x1000);
    }
    GT_STORE_P(object_ptr->ptr_40 , (void *) work_ptr);
  }
  offset = 0x800;
  if ((u8) frame.slot_40 == (u8) object2->s8_0)
  {
    offset = 0;
  }
  if ((u8) frame.slot_3f != (u8) object2->s8_1)
  {
    offset = offset | 0x1000;
  }
  frame.slot_3c = object_ptr->s16_40;
  if (frame.slot_3e != object2->s8_2)
  {
    offset = offset | 8;
  }
  if (frame.slot_3c != object2->s16_4)
  {
    offset = offset | 2;
  }
  if (frame.slot_3a != object2->s8_6)
  {
    offset = offset | 0x10;
  }
  if ((u8) frame.slot_39 != (u8) object2->s8_7)
  {
    offset = offset | 0x20;
  }
  if (frame.slot_38 != object2->s16_8)
  {
    offset = offset | 1;
  }
  if (frame.slot_36 != object2->s16_a)
  {
    offset = offset | 4;
  }
  if (frame.slot_34 != object2->s16_c)
  {
    offset = offset | 0x80;
  }
  if (frame.slot_32 != object2->s16_e)
  {
    offset = offset | 0x40;
  }
  if ((u8) frame.slot_2c != (u8) object2->s8_14)
  {
    offset = offset | 0x2000;
  }
  if (frame.slot_30 != object2->s16_10)
  {
    offset = offset | 0x100;
  }
  work_ptr = (void *) ((__INTPTR_TYPE__) ((s32) frame.slot_3d));
  if (frame.slot_2e != object2->s8_12)
  {
    offset = offset | 0x200;
  }
  if (frame.slot_2d != object2->s8_13)
  {
    offset = offset | 0x400;
  }
  if (work_ptr == ((void *) (__INTPTR_TYPE__) *(s8 *) (void *) (((u8 *) object2) + 0x3)))
  {
    if (work_ptr != 0)
    {
      item_ptr = (void *) object2;
      object_ptr = 0;
      if (object2->s8_16 == frame.slot_2a[0])
      {
        do
        {
          if (work_ptr == (((void *) object_ptr) + 1))
            goto label_1;
          temp_ptr = ((void *) object_ptr) + 1;
          aux_ptr = ((void *) item_ptr) + 0x17;
          item_ptr = ((void *) item_ptr) + 1;
          object_ptr = ((void *) object_ptr) + 1;
        }
        while ((*aux_ptr) == frame.slot_2a[(__UINTPTR_TYPE__) temp_ptr]);
      }
      goto label_2;
    }
    call_ptr = (void *) GT_LOAD_P(u8, value->ptr_8);
  }
  else
  {
    label_2:
    offset = offset | 0x4000;

    label_1:
    call_ptr = (void *) GT_LOAD_P(u8, value->ptr_8);

  }
  if (call_ptr == 0)
  {
    work_ptr = (void *) GT_LOAD_P(void, value->voidptr_24);
  }
  else
  {
    if (offset == 0)
      goto label_3;
    work_ptr = (void *) GT_LOAD_P(void, value->voidptr_24);
  }
  if (0 < ((s32) ((__INTPTR_TYPE__) work_ptr)))
  {
    FUN_8cdc_00090b70(value, (s32) ((__INTPTR_TYPE__) work_ptr));
  }
  FUN_8cdc_00090b70(value, offset + 1);
  if ((offset & 0x800) != 0)
  {
    FUN_003a7c90(value, (u8) frame.slot_40, (u8) object2->s8_0);
  }
  if ((offset & 0x1000) != 0)
  {
    FUN_003a7c90(value, (u8) frame.slot_3f, (u8) object2->s8_1);
  }
  if ((offset & 8) != 0)
  {
    FUN_003a7ca0(value, (s32) frame.slot_3e, (s32) object2->s8_2);
  }
  if ((offset & 2) != 0)
  {
    FUN_003a7cb0(value, (s32) frame.slot_3c, (s32) object2->s16_4);
  }
  if ((offset & 0x10) != 0)
  {
    FUN_003a7ca0(value, (s32) frame.slot_3a, (s32) object2->s8_6);
  }
  if ((offset & 0x20) != 0)
  {
    FUN_003a7c90(value, (u8) frame.slot_39, (u8) object2->s8_7);
  }
  if ((offset & 1) != 0)
  {
    FUN_003a7cb0(value, (s32) frame.slot_38, (s32) object2->s16_8);
  }
  if ((offset & 4) != 0)
  {
    FUN_003a7cb0(value, (s32) frame.slot_36, (s32) object2->s16_a);
  }
  if ((offset & 0x80) != 0)
  {
    FUN_003a7cb0(value, (s32) frame.slot_34, (s32) object2->s16_c);
  }
  if ((offset & 0x40) != 0)
  {
    FUN_003a7cb0(value, (s32) frame.slot_32, (s32) object2->s16_e);
  }
  if ((offset & 0x2000) != 0)
  {
    FUN_003a7c90(value, (u8) frame.slot_2c, (u8) object2->s8_14);
  }
  if ((offset & 0x100) != 0)
  {
    FUN_003a7cb0(value, (s32) frame.slot_30, (s32) object2->s16_10);
  }
  if ((offset & 0x200) != 0)
  {
    FUN_003a7ca0(value, (s32) frame.slot_2e, (s32) object2->s8_12);
  }
  if ((offset & 0x400) != 0)
  {
    FUN_003a7ca0(value, (s32) frame.slot_2d, (s32) object2->s8_13);
  }
  if ((offset & 0x4000) != 0)
  {
    work_ptr = (void *) ((__INTPTR_TYPE__) ((s32) object2->s8_3));
    FUN_6c6e_00090b70(value, (void *) (((u8 *) work_ptr) + 1));
    if (0 < ((s32) ((__INTPTR_TYPE__) work_ptr)))
    {
      object_ptr = 0;
      item_ptr = (void *) object2;
      do
      {
        aux_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) frame.slot_2a) + (u32) (__UINTPTR_TYPE__) object_ptr)));
        object_ptr = ((void *) object_ptr) + 1;
        FUN_003a7ca0(value, (s32) (*aux_ptr), (s32) item_ptr->s8_16);
        item_ptr = (LocalView_p2r9s_b02_00_000915d4_ptr2 *) (((u8 *) item_ptr) + 1);
      }
      while (work_ptr != object_ptr);
    }
  }
  call_ptr = (void *) GT_LOAD_P(u8, value->ptr_8);
  value->u32_24 = 0;
  value->s32_c = (value->s32_2c - value->s32_28) + 0x21;
  label_3:
  GT_STORE_P(value->ptr_8 , (void *) (((u8 *) call_ptr) + 1));

  value->s32_24 = value->s32_24 + 1;
  call_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_000915d4_tmp4, value->ptr_1c);
  FUN_927e_001274b0((void *) (((u8 *) call_ptr) + 0x20), call_ptr);
  FUN_ac5b_001274b0(call_ptr, object2);
  if (value->u32_4 <= ((value->s32_2c - value->s32_28) + 0x41U))
  {
    GT_STORE_P(value->ptr_10 , (void *) GT_LOAD_P(u8, value->ptr_8));
    FUN_00090ec4(value);
  }
  return 1;
}
