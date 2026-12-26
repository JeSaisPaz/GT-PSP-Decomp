/* GT PSP EBOOT 0x001eaa4c - leaf helper */
#include "p2r9g_b07_00.h"
u32 fn_str_mgraphface_001eaa4c(u32 value, u32 value2, s32 value3, Arg3Object_d718ce *value4)
{
  Frame_001eaa4c frame;
  s32 word;
  s32 data_word;
  LocalView_p2r9g_b07_00_001eaa4c_ptr *object_ptr;
  void *cursor;
  void *aux_ptr;
  LocalView_p2r9g_b07_00_001eaa4c_ptr2 *item_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b07_00_001eaa4c_tmp6 *node_ptr;
  void *call_ptr;
  u32 result;
  u32 call_result;
  Vtable_001eaa4c_tmp2 *record_ptr;
  Vtable_001eaa4c_tmp4 *owner_ptr;
  LocalView_p2r9g_b07_00_NestedView_001eaa4c_1 *scan_ptr;
  LocalView_p2r9g_b07_00_NestedView_001eaa4c_1 *data_ptr;
  (void) value;
  (void) value2;
  FUN_001ea140(&frame.slot_54, value2);
  scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_tmp6, frame.slot_54);
  if (0 < value3)
  {
    if (GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_tmp6, frame.slot_54) == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
    }
    FUN_00294674(&frame.slot_50, value4);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_50);
    if (GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_50) == 0)
    {
      FUN_00257b7c(gen_str_004a3f04);
    }
    temp_ptr = 0;
    call_ptr = (void *) ((__INTPTR_TYPE__) ((object_ptr->s32_18 - object_ptr->s32_14) >> 2));
    if (1 < value3)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, value4->ptr_4);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a3e0c);
        temp_ptr = 0;
      }
      else
      {
        (void) temp_ptr;
      }
      temp_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001eaa4c_2, GT_LOAD_P(Vtable_001eaa4c_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr));
    }
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_tmp6, frame.slot_54);
    if (GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_tmp6, frame.slot_54) == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
    }
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_tmp6, node_ptr->ptr_264);
    if ((call_ptr != 0) && ((cursor = 0, ((s32) (__INTPTR_TYPE__) temp_ptr) < ((s32) (__INTPTR_TYPE__) ((void *) node_ptr)))))
    {
      aux_ptr = temp_ptr;
      do
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_50);
        if (GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_50) == 0)
        {
          FUN_00257b7c(gen_str_004a3f04);
          data_word = 0;
        }
        record_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_50)->voidptr_0);
        GT_LOAD_FN(Vcall_001eaa4c_1, record_ptr->ptr_84)(frame.slot_58, object_ptr, cursor);
        FUN_00294674(frame.slot_4c, frame.slot_58);
        FUN_002579ec(frame.slot_58);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_4c[0]);
        item_ptr = (void *) ((((u8 *) scan_ptr) + 0x268) + (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 8));
        if (GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_4c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a3f04);
        }
        GT_LOAD_FN(Vcall_001eaa4c_3, GT_LOAD_P(Vtable_001eaa4c_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_5c, object_ptr, 0);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_5c);
        if (GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_5c) == 0)
        {
          FUN_00257b7c(gen_str_004a3e0c);
          aux_ptr = 0;
        }
        owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_5c)->voidptr_0);
        result = gt_fpu_bits(GT_LOAD_FN(Vcall_001eaa4c_2_f, owner_ptr->ptr_54)(object_ptr));
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_4c[0]);
        if (GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_4c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a3f04);
        }
        GT_LOAD_FN(Vcall_001eaa4c_3, GT_LOAD_P(Vtable_001eaa4c_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_60, object_ptr, 1);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_60);
        if (GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_60) == 0)
        {
          FUN_00257b7c(gen_str_004a3e0c);
          aux_ptr = 0;
        }
        else
        {
          owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_ptr, frame.slot_60)->voidptr_0);
        }
        cursor = cursor + 1;
        call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_001eaa4c_2_f, owner_ptr->ptr_54)(object_ptr));
        item_ptr->u32_4 = call_result;
        item_ptr->u32_0 = result;
        FUN_002579ec(&frame.slot_60);
        FUN_002579ec(&frame.slot_5c);
        FUN_002579ec(frame.slot_4c);
      }
      while ((call_ptr != cursor) && ((aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) cursor) + (u32) (__UINTPTR_TYPE__) temp_ptr)), ((void *) ((u8 *) cursor)) != ((void *) ((__INTPTR_TYPE__) (((u8 *) node_ptr) - ((u8 *) temp_ptr)))))));
    }
    FUN_002579ec(&frame.slot_50);
  }
  data_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_tmp6, frame.slot_54);
  if (GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_tmp6, frame.slot_54) == 0)
  {
    FUN_00257b7c(gen_str_004a3eb4);
  }
  if (GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_tmp6, frame.slot_54) == 0)
  {
    FUN_00257b7c(gen_str_004a3eb4);
    result = 0;
  }
  else
  {
    result = GT_LOAD_P(LocalView_p2r9g_b07_00_001eaa4c_tmp6, frame.slot_54)->u32_264;
  }
  FUN_001e9edc(data_ptr, result);
  return FUN_002579ec(&frame.slot_54);
}
