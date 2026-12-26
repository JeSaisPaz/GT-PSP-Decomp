/* GT PSP EBOOT 0x002fc770 - leaf helper */
#include "p2r9g_b11_01.h"
#include "../include/gt_fpu.h"
u32 p2r9g_p2r9g_b11_01_002fc770(Arg0Object_1b30db *value, Arg1Object_5638ed *value2, u32 value3, s8 value4)
{
  Frame_002fc770 frame;
  u8 word;
  u16 data_word;
  LocalView_p2r9g_b11_01_002fc770_ptr *object_ptr;
  LocalView_p2r9g_b11_01_002fc770_tmp *item_ptr;
  u16 *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  u32 offset;
  LocalView_p2r9g_b11_01_002fc770_ptr3 *node_ptr;
  u32 index;
  LocalView_p2r9g_b11_01_002fc770_ptr4 *record_ptr;
  u32 delta;
  float value_f;
  u64 result;
  s32 *data_ptr;
  u32 *work_ptr;
  s32 *state_ptr;
  u32 *value_ptr;
  s32 *context_ptr;
  u32 *target;
  s32 *handle;
  u32 *link;
  s32 buffer[32];
  s32 *ref;
  LocalView_p2r9g_b11_01_002fc770_ptr14 *owner_ptr;
  u8 *item;
  s32 state;
  u8 *buffer_bytes = (u8 *) buffer;
  data_word = value->u16_e2;
  if ((data_word & 0x2000) != 0)
  {
    GT_STORE_P(frame.slot_5c , (void *) (&value2->s32_38));
    offset = (value2->s32_3c - value2->s32_38) >> 2;
    if (((data_word & 1) != 0) || ((frame.slot_64 = 0, (data_word & 0x200) != 0)))
    {
      frame.slot_64 = 1;
    }
    frame.slot_68 = -1;
    if ((value4 == '\0') || ((frame.slot_68 = value->s32_d0, (-1) < frame.slot_68)))
    {
      if (((s32) offset) <= ((s32) frame.slot_64))
      {
        return 0;
      }
      node_ptr = (LocalView_p2r9g_b11_01_002fc770_ptr3 *) ((__INTPTR_TYPE__) (frame.slot_64 << 2));
      GT_STORE_P(frame.slot_50 , (void *) (((void *) value) + 0x20));
      frame.slot_60 = 0;
      index = frame.slot_64;
      frame.slot_58 = value3;
      GT_STORE_P(frame.slot_48 , (void *) node_ptr);
      do
      {
        object_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr3, frame.slot_5c)->voidptr_0)) + (u32) (__UINTPTR_TYPE__) node_ptr));
        node_ptr = ((void *) node_ptr) + 4;
        item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_002fc770_1, GT_LOAD_P(Vtable_002fc770_obj1, ((LocalView_p2r9g_b11_01_002fc770_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0))->ptr_0)->ptr_10)(gt_fpu_from_bits(GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_tmp, value->ptr_d8)->u32_20), GT_LOAD_P(void, object_ptr->voidptr_0), GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr4, frame.slot_50), frame.slot_68));
        delta = index & 0x1f;
        index = index + 1;
        if (item_ptr != 0)
        {
          frame.slot_60 = frame.slot_60 | (1 << delta);
        }
      }
      while (index != offset);
      if (frame.slot_60 == 0)
      {
        return 0;
      }
      object_ptr = (LocalView_p2r9g_b11_01_002fc770_ptr *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) buffer_bytes + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr, frame.slot_48)))));
      frame.slot_90 = (-1) - frame.slot_64;
      item = (u8 *) ((__INTPTR_TYPE__) ((-1) - frame.slot_64));
      offset = frame.slot_64;
      do
      {
        delta = offset & 0x1f;
        offset = offset + 1;
        if ((frame.slot_60 & (1 << delta)) != 0)
        {
          aux_ptr = (void *) FUN_002fd804(value2, frame.slot_58, item);
          GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) aux_ptr));
          if (aux_ptr != 0)
          {
            *aux_ptr = (*aux_ptr) & 0xfffe;
            FUN_002fd154(aux_ptr, value2);
          }
        }
        object_ptr = (void *) (&object_ptr->u32_4);
        item = item - 1;
      }
      while (offset != index);
      frame.slot_6c = 0;
      frame.slot_70 = (u32) GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_tmp, value->ptr_d8)->u16_7e;
      if (frame.slot_70 != 0)
      {
        GT_STORE_P(frame.slot_54 , (void *) (((void *) value) + 0x10));
        GT_STORE_P(frame.slot_4c , (Arg0Object_1b30db *) (((u8 *) value) + 0x2c));
        frame.slot_74 = 0;
        do
        {
          state = 0xc;
          do
          {
            word = state != (-1);
            state = state - 1;
          }
          while (word);
          state = 0xc;
          do
          {
            word = state != (-1);
            state = state - 1;
          }
          while (word);
          FUN_002fc66c(value, frame.slot_260, frame.slot_74, GT_LOAD_P(void, frame.slot_54), GT_LOAD_P(Arg0Object_1b30db, frame.slot_4c));
          frame.slot_78 = FUN_002fc764(value, frame.slot_180, frame.slot_74);
          frame.slot_8c = frame.slot_90;
          ref = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr, frame.slot_48);
          index = frame.slot_64;
          do
          {
            if ((frame.slot_60 & (1 << (index & 0x1f))) != 0)
            {
              owner_ptr = (LocalView_p2r9g_b11_01_002fc770_ptr14 *) (buffer_bytes + (index * 4));
              item_ptr = (LocalView_p2r9g_b11_01_002fc770_tmp *) ((__INTPTR_TYPE__) buffer[index]);
              frame.slot_84 = -1;
              node_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr3, frame.slot_5c)->voidptr_0)) + (u32) (__UINTPTR_TYPE__) ref))))));
              if (item_ptr != 0)
              {
                frame.slot_84 = (s32) item_ptr->s16_4;
              }
              frame.slot_7c = 0;
              if (0 < ((s32) frame.slot_78))
              {
                delta = 0;
                record_ptr = (void *) ref;
                do
                {
                  temp_ptr = (void *) FUN_00441d94(frame.slot_260 + (delta * 0x10), record_ptr);
                  call_ptr = (void *) FUN_91c7_00441d94(frame.slot_180 + (delta * 0x10));
                  state = GT_LOAD_FN(Vcall_002fc770_2, GT_LOAD_P(Vtable_002fc770_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, &frame.slot_320, temp_ptr, call_ptr, frame.slot_68);
                  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr4, frame.slot_50);
                  if ((-1) < state)
                  {
                    result = FUN_b144_003a8270(call_ptr, GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr4, frame.slot_50));
                    frame.slot_a0 = result;
                    FUN_003a8428(frame.slot_34c, (s32) result, (s32) (((u64) result) >> 0x20));
                    frame.slot_358 = frame.slot_320;
                    frame.slot_354 = frame.slot_31c;
                    frame.slot_350 = frame.slot_318;
                    data_ptr = handle;
                    work_ptr = link;
                    item_ptr = (void *) FUN_002fdd1c(value2, owner_ptr, 0, frame.slot_58, frame.slot_74, delta, frame.slot_34c, frame.slot_8c, 0, 0, call_ptr, &frame.slot_358);
                    if (item_ptr == 0)
                    {
                      return frame.slot_6c;
                    }
                    temp_ptr = (void *) FUN_00441d9c(call_ptr);
                    value_f = (float) thunk_FUN_00442324(&frame.slot_320, temp_ptr);
                    frame.slot_7c = frame.slot_7c | (1 << (delta & 0x1f));
                    item_ptr->f32_30 = GenNegF(value_f);
                    frame.slot_6c = 1;
                    value_f = GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_tmp, value->ptr_d8)->f32_64;
                    item_ptr->f32_24 = GenMulF(GenAddF(GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_tmp, value->ptr_d8)->f32_68, frame.slot_30c), 0.5f);
                    item_ptr->f32_28 = GenMulF(GenAddF(value_f, frame.slot_310), 0.5f);
                    item_ptr->f32_2c = GenMulF(GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_tmp, value->ptr_d8)->f32_6c, frame.slot_308);
                    GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fc770_3, owner_ptr->ptr_0)->u16_0 = (*((u16 *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fc770_3, owner_ptr->ptr_0))) | 1;
                    record_ptr = (void *) owner_ptr;
                  }
                  delta = delta + 1;
                }
                while (frame.slot_78 != delta);
              }
              if ((-1) < frame.slot_84)
              {
                record_ptr = (void *) (((u8 *) value2) + 0x60);
                frame.slot_320 = frame.slot_340;
                frame.slot_334 = 0;
                frame.slot_330 = frame.slot_340;
                frame.slot_324 = 0;
                frame.slot_314 = 0;
                object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr, value2->ptr_60)) + (frame.slot_84 * 0x54));
                state_ptr = (void *) record_ptr;
                value_ptr = (void *) object_ptr;
                context_ptr = (void *) record_ptr;
                target = (void *) object_ptr;
                handle = (void *) record_ptr;
                link = (void *) object_ptr;
                while (object_ptr != 0)
                {
                  if (frame.slot_74 == ((u32) ((s32) object_ptr->s8_4c)))
                  {
                    if ((frame.slot_7c & (1 << (object_ptr->u8_4d & 0x1f))) == 0)
                    {
                      temp_ptr = (void *) FUN_00441da4(frame.slot_180 + (((u32) object_ptr->u8_4d) * 0x10));
                      call_ptr = (void *) FUN_004427d4(temp_ptr);
                      state = GT_LOAD_FN(Vcall_002fc770_2, GT_LOAD_P(Vtable_002fc770_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, &frame.slot_300, GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr4, frame.slot_50), call_ptr, frame.slot_68);
                      if (state < 0)
                      {
                        state = (s32) object_ptr->s16_52;
                      }
                      else
                      {
                        object_ptr->u8_51 = 1;
                        value_f = (float) thunk_FUN_00442324(&frame.slot_300, temp_ptr);
                        frame.slot_6c = 1;
                        object_ptr->u32_30 = gt_fpu_bits(GenNegF(value_f));
                        result = FUN_003a8270(call_ptr, GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr4, frame.slot_50));
                        frame.slot_a0 = result;
                        FUN_003a8428((LocalView_p2r9g_b11_01_002fc770_ptr *) (((u8 *) object_ptr) + 12), (s32) result, (s32) (((u64) result) >> 0x20));
                        object_ptr->u32_0 = frame.slot_300;
                        object_ptr->u32_4 = frame.slot_2fc;
                        object_ptr->u32_8 = frame.slot_2f8;
                        *((u16 *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fc770_3, owner_ptr->ptr_0)) = (*((u16 *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fc770_3, owner_ptr->ptr_0))) | 1;
                        state = (s32) object_ptr->s16_52;
                      }
                    }
                    else
                    {
                      state = (s32) object_ptr->s16_52;
                    }
                  }
                  else
                  {
                    state = (s32) object_ptr->s16_52;
                  }
                  if (state < 0)
                    break;
                  object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr, record_ptr->ptr_0)) + (state * 0x54));
                }

              }
            }
            index = index + 1;
            ref = (s32 *) (((u8 *) ref) + 4);
            frame.slot_8c = frame.slot_8c + (-1);
          }
          while (index != offset);
          frame.slot_74 = frame.slot_74 + 1;
        }
        while (frame.slot_70 != frame.slot_74);
      }
      object_ptr = (LocalView_p2r9g_b11_01_002fc770_ptr *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) buffer_bytes + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9g_b11_01_002fc770_ptr, frame.slot_48)))));
      index = frame.slot_64;
      do
      {
        delta = index & 0x1f;
        index = index + 1;
        if ((((frame.slot_60 & (1 << delta)) != 0) && ((aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0), aux_ptr != 0))) && (((*aux_ptr) & 1) != 0))
        {
          FUN_002fd2d8(aux_ptr, value2);
        }
        object_ptr = ((void *) object_ptr) + 4;
      }
      while (index != offset);
      return frame.slot_6c;
    }
  }
  return 0;
}
