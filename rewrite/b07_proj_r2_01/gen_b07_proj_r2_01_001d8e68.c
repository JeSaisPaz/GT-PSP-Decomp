/* GT PSP EBOOT 0x001d8e68 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d8e68(Arg0Object_205ed9 *value, Arg1Object_09e856 *object2)
{
  Frame_001d8e68 frame;
  u32 offset;
  s32 state;
  u32 delta;
  s32 distance;
  LocalView_b07_proj_r2_01_001d8e68_ptr *object_ptr;
  LocalView_b07_proj_r2_01_001d8e68_obj2 *aux_ptr;
  LocalView_b07_proj_r2_01_001d8e68_ptr3 *item_ptr;
  u32 status;
  void *temp_ptr;
  Vtable_001d8e68_ptr *node_ptr;
  Vtable_001d8e68_ptr2 *record_ptr;
  object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_ptr, object2->ptr_0);
  distance = ((s32) ((value->u32_140 ^ 0x200) << 0x16)) >> 0x1f;
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a34f8);
  }
  offset = GT_LOAD_FN(Vcall_001d8e68_1, GT_LOAD_P(Vtable_001d8e68_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr);
  if (offset == 0)
  {
    value = (Arg0Object_205ed9 *) (((u8 *) (((void *) value) + (distance * (-0xc)))) + 0x110);
    frame.slot_74 = value->s32_c;
    value->u32_c = 0;
    frame.slot_70 = value->u32_10;
    value->u32_10 = 0;
    frame.slot_6c = value->u32_14;
    value->u32_14 = 0;
    FUN_00402684(frame.slot_74, frame.slot_70, frame.slot_a0);
    if (frame.slot_74 != 0)
    {
      FUN_00331254(frame.slot_74);
    }
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_ptr, object2->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a34f8);
      state = 0;
    }
    node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) object_ptr)[0]);
    GT_LOAD_FN(Vcall_001d8e68_2, node_ptr->ptr_84)(&frame.slot_7c, object_ptr, 0);
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj1, frame.slot_7c) == 0)
    {
      FUN_00257b7c(gen_str_004a34f8);
      state = 0;
    }
    node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj1, frame.slot_7c))[0]);
    state = GT_LOAD_FN(Vcall_001d8e68_3, node_ptr->ptr_78)(GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj1, frame.slot_7c));
    FUN_002579ec(&frame.slot_7c);
    if (state != 0)
    {
      value = (Arg0Object_205ed9 *) (((u8 *) (((void *) value) + (distance * (-0xc)))) + 0x110);
      frame.slot_50 = 0x3f800000;
      object_ptr = (void *) (&value->s32_c);
      frame.slot_40[3] = 0x3f800000;
      frame.slot_40[2] = 0x3f800000;
      frame.slot_40[1] = 0x3f800000;
      frame.slot_40[0] = 0x3f800000;
      frame.slot_44 = 0x3f800000;
      frame.slot_48 = 0x3f800000;
      frame.slot_4c = 0x3f800000;
      delta = (value->s32_10 - value->s32_c) >> 4;
      if (offset < delta)
      {
        FUN_f4d7_00402570(object_ptr, value->s32_c + (offset * 0x10), gt_ptr_from_u32((u32) value->s32_10));
      }
      else
      {
        fn_str_vector_m_fill_insert_50e6_0040329c(object_ptr, value->s32_10, offset - delta, &frame.slot_50);
      }
      delta = 0;
      aux_ptr = (void *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_ptr, object2->ptr_0);
      do
      {
        if (aux_ptr == 0)
        {
          FUN_00257b7c(gen_str_004a34f8);
          distance = 0;
        }
        record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) aux_ptr)[0]);
        GT_LOAD_FN(Vcall_001d8e68_2, record_ptr->ptr_84)(&frame.slot_78, aux_ptr, delta);
        aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78);
        if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78) == 0)
        {
          FUN_00257b7c(gen_str_004a34f8);
          distance = 0;
        }
        record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78))[0]);
        distance = GT_LOAD_FN(Vcall_001d8e68_3, record_ptr->ptr_7c)(aux_ptr);
        aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78);
        if (distance == 3)
        {
          if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78) == 0)
          {
            FUN_00257b7c(gen_str_004a34f8);
            distance = 0;
          }
          record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78))[0]);
          GT_LOAD_FN(Vcall_001d8e68_2, record_ptr->ptr_84)(&frame.slot_80, aux_ptr, 0);
          aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_80);
          if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_80) == 0)
          {
            FUN_00257b7c(gen_str_004a34f8);
            distance = 0;
          }
          record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_80))[0]);
          frame.slot_40[0] = gt_fpu_bits(GT_LOAD_FN(Vcall_001d8e68_1_f, record_ptr->ptr_54)(aux_ptr));
          FUN_002579ec(&frame.slot_80);
          aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78);
          if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78) == 0)
          {
            FUN_00257b7c(gen_str_004a34f8);
            distance = 0;
          }
          record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78))[0]);
          GT_LOAD_FN(Vcall_001d8e68_2, record_ptr->ptr_84)(&frame.slot_84, aux_ptr, 1);
          aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_84);
          if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_84) == 0)
          {
            FUN_00257b7c(gen_str_004a34f8);
            distance = 0;
          }
          record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_84))[0]);
          frame.slot_40[1] = gt_fpu_bits(GT_LOAD_FN(Vcall_001d8e68_1_f, record_ptr->ptr_54)(aux_ptr));
          FUN_002579ec(&frame.slot_84);
          aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78);
          if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78) == 0)
          {
            FUN_00257b7c(gen_str_004a34f8);
            distance = 0;
          }
          record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78))[0]);
          GT_LOAD_FN(Vcall_001d8e68_2, record_ptr->ptr_84)(&frame.slot_88, aux_ptr, 2);
          aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_88);
          if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_88) == 0)
          {
            FUN_00257b7c(gen_str_004a34f8);
            distance = 0;
          }
          record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_88))[0]);
          frame.slot_40[2] = gt_fpu_bits(GT_LOAD_FN(Vcall_001d8e68_1_f, record_ptr->ptr_54)(aux_ptr));
          FUN_002579ec(&frame.slot_88);
          frame.slot_40[3] = 0x3f800000;
          label_1:
          distance = object_ptr->s32_0;

        }
        else
        {
          if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78) == 0)
          {
            FUN_00257b7c(gen_str_004a34f8);
            distance = 0;
          }
          record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78))[0]);
          distance = GT_LOAD_FN(Vcall_001d8e68_3, record_ptr->ptr_7c)(aux_ptr);
          aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78);
          if (distance == 4)
          {
            if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78) == 0)
            {
              FUN_00257b7c(gen_str_004a34f8);
              distance = 0;
            }
            record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78))[0]);
            GT_LOAD_FN(Vcall_001d8e68_2, record_ptr->ptr_84)(&frame.slot_8c, aux_ptr, 0);
            aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_8c);
            if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_8c) == 0)
            {
              FUN_00257b7c(gen_str_004a34f8);
              distance = 0;
            }
            record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_8c))[0]);
            frame.slot_40[0] = gt_fpu_bits(GT_LOAD_FN(Vcall_001d8e68_1_f, record_ptr->ptr_54)(aux_ptr));
            FUN_002579ec(&frame.slot_8c);
            aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78);
            if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78) == 0)
            {
              FUN_00257b7c(gen_str_004a34f8);
              distance = 0;
            }
            record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78))[0]);
            GT_LOAD_FN(Vcall_001d8e68_2, record_ptr->ptr_84)(&frame.slot_90, aux_ptr, 1);
            aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_90);
            if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_90) == 0)
            {
              FUN_00257b7c(gen_str_004a34f8);
              distance = 0;
            }
            record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_90))[0]);
            frame.slot_40[1] = gt_fpu_bits(GT_LOAD_FN(Vcall_001d8e68_1_f, record_ptr->ptr_54)(aux_ptr));
            FUN_002579ec(&frame.slot_90);
            aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78);
            if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78) == 0)
            {
              FUN_00257b7c(gen_str_004a34f8);
              distance = 0;
            }
            record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78))[0]);
            GT_LOAD_FN(Vcall_001d8e68_2, record_ptr->ptr_84)(&frame.slot_94, aux_ptr, 2);
            aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_94);
            if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_94) == 0)
            {
              FUN_00257b7c(gen_str_004a34f8);
              distance = 0;
            }
            record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_94))[0]);
            frame.slot_40[2] = gt_fpu_bits(GT_LOAD_FN(Vcall_001d8e68_1_f, record_ptr->ptr_54)(aux_ptr));
            FUN_002579ec(&frame.slot_94);
            aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78);
            if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78) == 0)
            {
              FUN_00257b7c(gen_str_004a34f8);
              distance = 0;
            }
            record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_78))[0]);
            GT_LOAD_FN(Vcall_001d8e68_2, record_ptr->ptr_84)(&frame.slot_98, aux_ptr, 3);
            aux_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_98);
            if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_98) == 0)
            {
              FUN_00257b7c(gen_str_004a34f8);
              distance = 0;
            }
            record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_obj2, frame.slot_98))[0]);
            frame.slot_40[3] = gt_fpu_bits(GT_LOAD_FN(Vcall_001d8e68_1_f, record_ptr->ptr_54)(aux_ptr));
            FUN_002579ec(&frame.slot_98);
            goto label_1;
          }
          distance = (s32) (__UINTPTR_TYPE__) object_ptr->s32_0;
        }
        FUN_859a_001601c4((delta * 0x10) + distance, frame.slot_40);
        delta = delta + 1;
        FUN_002579ec(&frame.slot_78);
        if (offset == delta)
        {
          return;
        }
        aux_ptr = (void *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_ptr, object2->ptr_0);
      }
      while (1);
    }
    frame.slot_40[0] = 0x3f800000;
    frame.slot_40[3] = 0x3f800000;
    frame.slot_40[2] = 0x3f800000;
    frame.slot_40[1] = 0x3f800000;
    delta = 0;
    do
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_ptr, object2->ptr_0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
      }
      status = delta + 1;
      GT_LOAD_FN(Vcall_001d8e68_2, GT_LOAD_P(Vtable_001d8e68_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_9c, object_ptr, delta);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_ptr, frame.slot_9c);
      if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d8e68_ptr, frame.slot_9c) == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
      }
      frame.slot_40[delta] = gt_fpu_bits(GT_LOAD_FN(Vcall_001d8e68_1_f, GT_LOAD_P(Vtable_001d8e68_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
      FUN_002579ec(&frame.slot_9c);
    }
    while ((offset != status) && ((delta = status, status != 4)));
    value = (Arg0Object_205ed9 *) (((u8 *) (((void *) value) + (distance * (-0xc)))) + 0x110);
    frame.slot_60 = 0x3f800000;
    item_ptr = (void *) (&value->s32_c);
    frame.slot_54 = 0x3f800000;
    frame.slot_58 = 0x3f800000;
    frame.slot_5c = 0x3f800000;
    distance = value->s32_10;
    offset = (distance - value->s32_c) >> 4;
    if (offset < 2)
    {
      fn_str_vector_m_fill_insert_1ba5_0040329c(item_ptr, distance, 1 - offset, &frame.slot_60);
      temp_ptr = GT_LOAD_P(void, item_ptr->voidptr_0);
    }
    else
    {
      FUN_00402570(item_ptr, value->s32_c + 0x10, distance);
      temp_ptr = GT_LOAD_P(void, item_ptr->voidptr_0);
    }
    FUN_3978_001601c4(temp_ptr, frame.slot_40);
  }
  return;
}
