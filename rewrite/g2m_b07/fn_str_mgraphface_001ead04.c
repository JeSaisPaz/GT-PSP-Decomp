/* GT PSP EBOOT 0x001ead04 - leaf helper */
#include "g2m_b07.h"
u32 fn_str_mgraphface_001ead04(GT_PTR32(s32) *object, u32 value2, s32 value3, Arg3Object_9b9980 *object4)
{
  Frame_001ead04 frame;
  LocalView_g2m_b07_001ead04_ptr *object_ptr;
  u32 result;
  u8 *cursor;
  void *aux_ptr;
  s32 offset;
  LocalView_g2m_b07_001ead04_tmp5 *item_ptr;
  LocalView_g2m_b07_001ead04_ptr2 *node_ptr;
  u32 call_result;
  Vtable_001ead04_tmp3 *record_ptr;
  (void) value2;
  FUN_001ea140(&frame.slot_58, value2);
  item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58);
  if (value3 < 1)
  {
    if (GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58) == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
    }
    cursor = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58);
    item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, item_ptr->ptr_264);
    if (GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58) == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
    }
    node_ptr = (void *) (cursor + 0x268);
    FUN_00294a70(&frame.slot_54);
    if (item_ptr != 0)
    {
      cursor = 0;
      do
      {
        FUN_00294a70(frame.slot_50);
        object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_50[0]);
        if (GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_50[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a3f04);
          result = node_ptr->u32_0;
        }
        else
        {
          result = node_ptr->u32_0;
        }
        FUN_00283eec(frame.slot_6c, GenBitsF32(result));
        aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_18);
        if (aux_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
        {
          fn_str_vector_m_insert_aux_0038603c(&object_ptr->s32_14, aux_ptr, frame.slot_6c);
        }
        else
        {
          offset = 0;
          if (aux_ptr != 0)
          {
            thunk_FUN_00257a78(aux_ptr, frame.slot_6c);
            offset = object_ptr->s32_18;
          }
          object_ptr->s32_18 = offset + 4;
        }
        FUN_002579ec(frame.slot_6c);
        object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_50[0]);
        if (GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_50[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a3f04);
          result = node_ptr->u32_4;
        }
        else
        {
          result = node_ptr->u32_4;
        }
        FUN_00283eec(frame.slot_70, GenBitsF32(result));
        aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_18);
        if (aux_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
        {
          fn_str_vector_m_insert_aux_0038603c(&object_ptr->s32_14, aux_ptr, frame.slot_70);
        }
        else
        {
          offset = 0;
          if (aux_ptr != 0)
          {
            thunk_FUN_00257a78(aux_ptr, frame.slot_70);
            offset = object_ptr->s32_18;
          }
          object_ptr->s32_18 = offset + 4;
        }
        FUN_002579ec(frame.slot_70);
        object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_54);
        if (GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_54) == 0)
        {
          FUN_00257b7c(gen_str_004a3f04);
        }
        aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_18);
        if (aux_ptr == GT_LOAD_P(void, object_ptr->voidptr_1c))
        {
          fn_str_vector_m_insert_aux_0038603c(&object_ptr->s32_14, aux_ptr, frame.slot_50);
        }
        else
        {
          offset = 0;
          if (aux_ptr != 0)
          {
            thunk_FUN_00257a78(aux_ptr, frame.slot_50);
            offset = object_ptr->s32_18;
          }
          object_ptr->s32_18 = offset + 4;
        }
        cursor = cursor + 1;
        FUN_002579ec(frame.slot_50);
        node_ptr = ((void *) node_ptr) + 8;
      }
      while (((void *) item_ptr) != cursor);
    }
    if (((void *) object) != (&frame.slot_54))
    {
      FUN_6c6e_00257ad8(object, GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_54));
    }
    FUN_002579ec(&frame.slot_54);
  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, object4->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3e0c);
    }
    result = FUN_00294330();
    cursor = (void *) FUN_00272f20(item_ptr, result);
    item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58);
    if (cursor == 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, object4->ptr_0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a3e0c);
      }
      result = FUN_002403e0();
      item_ptr = (void *) FUN_00272f20(item_ptr, result);
      if (item_ptr != 0)
      {
        FUN_6c6e_002409b8(&frame.slot_68, object4);
        if (GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_68) == 0)
        {
          FUN_00257b7c(gen_str_004a3eac);
          item_ptr = 0;
        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_68)->voidptr_14);
        }
        FUN_002579ec(&frame.slot_68);
        cursor = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58);
        if (item_ptr != 0)
        {
          if (GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58) == 0)
          {
            FUN_00257b7c(gen_str_004a3eb4);
          }
          FUN_001e9a30(cursor, item_ptr);
        }
      }
    }
    else
    {
      if (GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58) == 0)
      {
        FUN_6c6e_00257b7c(gen_str_004a3eb4, object4);
      }
      FUN_00294674(frame.slot_50, object4);
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_50[0]);
      node_ptr = ((void *) item_ptr) + 0x268;
      if (GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_50[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a3f04);
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58);
      cursor = (u8 *) ((__INTPTR_TYPE__) ((object_ptr->s32_18 - object_ptr->s32_14) >> 2));
      if (GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58) == 0)
      {
        FUN_00257b7c(gen_str_004a3eb4);
      }
      FUN_001e9a28(item_ptr, cursor);
      if (cursor != 0)
      {
        item_ptr = 0;
        do
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_50[0]);
          if (GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_50[0]) == 0)
          {
            FUN_00257b7c(gen_str_004a3f04);
            aux_ptr = GT_LOAD_P(void, gen_ptr_00000000);
          }
          else
          {
            aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_50[0])->voidptr_0);
          }
          GT_LOAD_FN(Vcall_001ead04_1, GT_LOAD_P(Vtable_001ead04_tmp3, *((GT_PTR32(void) *) (void *) (object_ptr)))->ptr_84)(frame.slot_5c, object_ptr, item_ptr);
          FUN_00294674(&frame.slot_54, frame.slot_5c);
          FUN_002579ec(frame.slot_5c);
          object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_54);
          if (GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_54) == 0)
          {
            FUN_00257b7c(gen_str_004a3f04);
            record_ptr = GT_LOAD_P(void, gen_ptr_00000000);
          }
          else
          {
            record_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_54)->voidptr_0);
          }
          GT_LOAD_FN(Vcall_001ead04_1, record_ptr->ptr_84)(&frame.slot_60, object_ptr, 0);
          object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_60);
          if (GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_60) == 0)
          {
            FUN_00257b7c(gen_str_004a3e0c);
            record_ptr = GT_LOAD_P(void, gen_ptr_00000000);
          }
          else
          {
            record_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_60)->voidptr_0);
          }
          result = gt_fpu_bits(GT_LOAD_FN(Vcall_001ead04_2, record_ptr->ptr_54)(object_ptr));
          object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_54);
          if (GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_54) == 0)
          {
            FUN_00257b7c(gen_str_004a3f04);
          }
          GT_LOAD_FN(Vcall_001ead04_3, GT_LOAD_P(Vtable_001ead04_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_64, object_ptr, 1);
          object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_64);
          if (GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_64) == 0)
          {
            FUN_00257b7c(gen_str_004a3e0c);
            record_ptr = GT_LOAD_P(void, gen_ptr_00000000);
          }
          else
          {
            record_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b07_001ead04_ptr, frame.slot_64)->voidptr_0);
          }
          item_ptr = ((void *) item_ptr) + 1;
          call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_001ead04_2, record_ptr->ptr_54)(object_ptr));
          node_ptr->u32_4 = call_result;
          node_ptr->u32_0 = result;
          FUN_002579ec(&frame.slot_64);
          FUN_002579ec(&frame.slot_60);
          FUN_002579ec(&frame.slot_54);
          node_ptr = (LocalView_g2m_b07_001ead04_ptr2 *) (((u8 *) node_ptr) + 8);
        }
        while (((void *) cursor) != item_ptr);
      }
      FUN_002579ec(frame.slot_50);
    }
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58);
  if (GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58) == 0)
  {
    FUN_00257b7c(gen_str_004a3eb4);
  }
  if (GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58) == 0)
  {
    FUN_00257b7c(gen_str_004a3eb4);
    result = 0xc0dcdc7;
  }
  else
  {
    result = GT_LOAD_P(LocalView_g2m_b07_001ead04_tmp5, frame.slot_58)->u32_264;
  }
  FUN_001e9edc(item_ptr, result);
  return FUN_002579ec(&frame.slot_58);
}
