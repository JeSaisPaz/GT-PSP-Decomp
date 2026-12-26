/* GT PSP EBOOT 0x002fe5d4 - leaf helper */
#include "p2r9s_b11_01.h"
void p2r9s_p2r9s_b11_01_002fe5d4(Arg0Object_ab028e *object, s32 value2)
{
  Frame_002fe5d4 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s16 state;
  s32 offset;
  void *aux_ptr;
  LocalView_p2r9s_b11_01_002fe5d4_tmp3 *object_ptr;
  LocalView_p2r9s_b11_01_002fe5d4_ptr *item_ptr;
  LocalView_p2r9s_b11_01_NestedView_002fe5d4_4 *temp_ptr;
  object_ptr = (LocalView_p2r9s_b11_01_002fe5d4_tmp3 *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (value2 * 0xf0));
  FUN_002f9994(object_ptr, object);
  if ((object_ptr->u16_e2 & 0x4000) != 0)
  {
    item_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b11_01_002fe5d4_ptr, object->ptr_7c)) + (object_ptr->s16_ea * 6));
    frame.slot_64 = (u8) ((u32) ((__UINTPTR_TYPE__) object));
    aux_ptr = (void *) ((__INTPTR_TYPE__) (-1));
    offset = object->s32_0 + (item_ptr->s16_0 * 0xf0);
    frame.slot_58 = 0;
    frame.slot_54 = 0;
    frame.slot_70[2] = 0;
    frame.slot_70[3] = 0;
    if (offset != 0)
    {
      aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) ((s16) (((s16) ((offset - object->s32_0) >> 4)) * (-0x1111)))));
    }
    frame.slot_70[1] = 0xffff;
    GT_STORE_P(frame.slot_48 , 0);
    frame.slot_70[0] = (s16) ((__INTPTR_TYPE__) aux_ptr);
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
    {
      GT_STORE_P(frame.slot_48 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_0)) + (u32) (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0xf0)));
    }
    frame.slot_90 = (((u32) (((u32) GenLoadLE(&frame.slot_90, 1, 3)) & 16777215)) << 8) | (((u32) frame.slot_64) & 255);
    frame.slot_50 = frame.slot_90;
    GT_STORE_P(frame.slot_44 , 0);
    GT_STORE_P(frame.slot_68 , (void *) object);
    GT_STORE_P(frame.slot_4c , (void *) object);
    while (1)
    {
      if (GT_LOAD_P(Arg0Object_ab028e, frame.slot_48) == 0)
        break;
      if (((void *) object_ptr) == GT_LOAD_P(Arg0Object_ab028e, frame.slot_48))
      {
        FUN_00444004(&frame.slot_40, frame.slot_70, &frame.slot_50);
        frame.slot_50 = frame.slot_40;
        GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(s32, frame.slot_3c));
        GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, frame.slot_38));
        GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(void, frame.slot_34));
      }
      else
      {
        GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(Arg0Object_ab028e, frame.slot_48));
        state = FUN_00442d74(GT_LOAD_P(Arg0Object_ab028e, frame.slot_48), &frame.slot_50, object);
        GT_STORE_P(frame.slot_48 , 0);
        if ((-1) < state)
        {
          GT_STORE_P(frame.slot_48 , (void *) (GT_LOAD_P(void, GT_LOAD_P(Arg0Object_ab028e, frame.slot_4c)->voidptr_0) + (state * 0xf0)));
        }
      }
    }

    item_ptr->s16_0 = frame.slot_70[0];
    if (frame.slot_70[0] < 0)
    {
      item_ptr->s16_2 = item_ptr->s16_2 | 0x8000;
    }
  }
  FUN_002fd778(object, value2);
  GT_STORE_P(frame.slot_48 , 0);
  if (((s16) object->s32_1c) < 0)
  {
    GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(LocalView_p2r9s_b11_01_NestedView_002fe5d4_2, object->ptr_24));
  }
  else
  {
    GT_STORE_P(frame.slot_48 , (void *) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b11_01_NestedView_002fe5d4_2, object->ptr_24)->voidptr_0) + (((s16) object->s32_1c) * 0xf0)));
    GT_STORE_P(frame.slot_4c , (void *) GT_LOAD_P(LocalView_p2r9s_b11_01_NestedView_002fe5d4_2, object->ptr_24));
  }
  GT_STORE_P(frame.slot_44 , 0);
  do
  {
    temp_ptr = (void *) GT_LOAD_P(Arg0Object_ab028e, frame.slot_48);
    aux_ptr = 0;
    if (GT_LOAD_P(Arg0Object_ab028e, frame.slot_48) == 0)
    {
      label_1:
      state = -1;

      object_ptr->s16_e8 = (s16) object->s32_c;
      if (object_ptr != 0)
      {
        state = ((s16) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - GT_LOAD_P(LocalView_p2r9s_b11_01_NestedView_002fe5d4_2, object->ptr_14)->s32_0)) >> 4)))) * (-0x1111);
      }
      if (((s16) object->s32_c) == (-1))
      {
        object->s16_e = state;
      }
      object->s16_c = state;
      object->s32_10 = object->s32_10 + 1;
      return;
    }
    if (((void *) object_ptr) == GT_LOAD_P(Arg0Object_ab028e, frame.slot_48))
    {
      FUN_00444120(frame.slot_30, &object->s32_1c, &frame.slot_50);
      goto label_1;
    }
    if ((-1) < GT_LOAD_P(Arg0Object_ab028e, frame.slot_48)->s16_e8)
    {
      aux_ptr = GT_LOAD_P(void, GT_LOAD_P(Arg0Object_ab028e, frame.slot_4c)->voidptr_0) + (GT_LOAD_P(Arg0Object_ab028e, frame.slot_48)->s16_e8 * 0xf0);
    }
    GT_STORE_P(frame.slot_48 , (void *) aux_ptr);
    GT_STORE_P(frame.slot_44 , (void *) temp_ptr);
  }
  while (1);
}
