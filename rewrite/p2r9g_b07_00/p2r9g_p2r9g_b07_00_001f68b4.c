/* GT PSP EBOOT 0x001f68b4 - leaf helper */
#include "p2r9g_b07_00.h"
s32 *p2r9g_p2r9g_b07_00_001f68b4(s32 *object, void *value2)
{
  Frame_001f68b4 frame;
  LocalView_p2r9g_b07_00_001f68b4_tmp *object_ptr;
  float *aux_ptr;
  LocalView_p2r9g_b07_00_001f68b4_tmp2 *item_ptr;
  u32 result;
  s32 *temp_ptr;
  u32 *call_ptr;
  void *cursor;
  float value_f;
  float scale_f;
  float ratio_f;
  FUN_00272aa0(object);
  object_ptr = (void *) FUN_7faa_001f68a0(value2);
  if (object_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
  {
    FUN_00294c1c(&frame.slot_54, 4);
    call_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_54)->voidptr_14);
    aux_ptr = (void *) FUN_001f5b54(value2, 0);
    value_f = *aux_ptr;
    object_ptr = 0;
    if (0.0f <= value_f)
    {
      ratio_f = 255.0f;
      if (value_f <= 1.0f)
      {
        ratio_f = GenMulF(value_f, 255.0f);
      }
      object_ptr = (LocalView_p2r9g_b07_00_001f68b4_tmp *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(ratio_f));
    }
    FUN_00281b1c(&frame.slot_58, object_ptr);
    if (call_ptr != (&frame.slot_58))
    {
      FUN_70d5_00257ad8(call_ptr, frame.slot_58);
    }
    FUN_002579ec(&frame.slot_58);
    call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_54)->voidptr_14)) + 4);
    object_ptr = (void *) FUN_001f5b54(value2, 0);
    value_f = object_ptr->f32_4;
    object_ptr = 0;
    if (0.0f <= value_f)
    {
      ratio_f = 255.0f;
      if (value_f <= 1.0f)
      {
        ratio_f = GenMulF(value_f, 255.0f);
      }
      object_ptr = (LocalView_p2r9g_b07_00_001f68b4_tmp *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(ratio_f));
    }
    FUN_00281b1c(&frame.slot_5c, object_ptr);
    if (call_ptr != (&frame.slot_5c))
    {
      FUN_70d5_00257ad8(call_ptr, frame.slot_5c);
    }
    FUN_002579ec(&frame.slot_5c);
    call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_54)->voidptr_14)) + 8);
    object_ptr = (void *) FUN_001f5b54(value2, 0);
    value_f = object_ptr->f32_8;
    object_ptr = 0;
    if (0.0f <= value_f)
    {
      ratio_f = 255.0f;
      if (value_f <= 1.0f)
      {
        ratio_f = GenMulF(value_f, 255.0f);
      }
      object_ptr = (LocalView_p2r9g_b07_00_001f68b4_tmp *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(ratio_f));
    }
    FUN_00281b1c(&frame.slot_60, object_ptr);
    if (call_ptr != (&frame.slot_60))
    {
      FUN_70d5_00257ad8(call_ptr, frame.slot_60);
    }
    FUN_002579ec(&frame.slot_60);
    call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_54)->voidptr_14)) + 0xc);
    object_ptr = (void *) FUN_001f5b54(value2, 0);
    value_f = object_ptr->f32_c;
    object_ptr = 0;
    if (0.0f <= value_f)
    {
      ratio_f = 255.0f;
      if (value_f <= 1.0f)
      {
        ratio_f = GenMulF(value_f, 255.0f);
      }
      object_ptr = (LocalView_p2r9g_b07_00_001f68b4_tmp *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(ratio_f));
    }
    FUN_00281b1c(&frame.slot_64, object_ptr);
    if (call_ptr != (&frame.slot_64))
    {
      FUN_70d5_00257ad8(call_ptr, frame.slot_64);
    }
    FUN_002579ec(&frame.slot_64);
  }
  else
  {
    FUN_00294c1c(&frame.slot_54, 4);
    object_ptr = 0;
    cursor = 0;
    value_f = 255.0f;
    do
    {
      item_ptr = (void *) FUN_f7b7_001f5b54(value2, object_ptr);
      if (item_ptr->s32_10 < 0)
      {
        FUN_00294c1c(frame.slot_50, 4);
        call_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_50[0])->voidptr_14);
        aux_ptr = (void *) FUN_f7b7_001f5b54(value2, object_ptr);
        ratio_f = *aux_ptr;
        item_ptr = 0;
        if (0.0f <= ratio_f)
        {
          scale_f = 255.0f;
          if (ratio_f <= 1.0f)
          {
            scale_f = GenMulF(ratio_f, value_f);
          }
          item_ptr = (LocalView_p2r9g_b07_00_001f68b4_tmp2 *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(scale_f));
        }
        FUN_00281b1c(&frame.slot_70, item_ptr);
        if (call_ptr != (&frame.slot_70))
        {
          FUN_70d5_00257ad8(call_ptr, frame.slot_70);
        }
        FUN_002579ec(&frame.slot_70);
        call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_50[0])->voidptr_14)) + 4);
        item_ptr = (void *) FUN_f7b7_001f5b54(value2, object_ptr);
        ratio_f = item_ptr->f32_4;
        item_ptr = 0;
        if (0.0f <= ratio_f)
        {
          scale_f = 255.0f;
          if (ratio_f <= 1.0f)
          {
            scale_f = GenMulF(ratio_f, value_f);
          }
          item_ptr = (LocalView_p2r9g_b07_00_001f68b4_tmp2 *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(scale_f));
        }
        FUN_00281b1c(&frame.slot_74, item_ptr);
        if (call_ptr != (&frame.slot_74))
        {
          FUN_70d5_00257ad8(call_ptr, frame.slot_74);
        }
        FUN_002579ec(&frame.slot_74);
        call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_50[0])->voidptr_14)) + 8);
        item_ptr = (void *) FUN_f7b7_001f5b54(value2, object_ptr);
        ratio_f = item_ptr->f32_8;
        item_ptr = 0;
        if (0.0f <= ratio_f)
        {
          scale_f = 255.0f;
          if (ratio_f <= 1.0f)
          {
            scale_f = GenMulF(ratio_f, value_f);
          }
          item_ptr = (LocalView_p2r9g_b07_00_001f68b4_tmp2 *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(scale_f));
        }
        FUN_00281b1c(&frame.slot_78, item_ptr);
        if (call_ptr != (&frame.slot_78))
        {
          FUN_70d5_00257ad8(call_ptr, frame.slot_78);
        }
        FUN_002579ec(&frame.slot_78);
        call_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_50[0])->voidptr_14)) + 0xc);
        item_ptr = (void *) FUN_f7b7_001f5b54(value2, object_ptr);
        ratio_f = item_ptr->f32_c;
        item_ptr = 0;
        if (0.0f <= ratio_f)
        {
          scale_f = 255.0f;
          if (ratio_f <= 1.0f)
          {
            scale_f = GenMulF(ratio_f, value_f);
          }
          item_ptr = (LocalView_p2r9g_b07_00_001f68b4_tmp2 *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(scale_f));
        }
        FUN_00281b1c(&frame.slot_7c, item_ptr);
        if (call_ptr != (&frame.slot_7c))
        {
          FUN_70d5_00257ad8(call_ptr, frame.slot_7c);
        }
        FUN_002579ec(&frame.slot_7c);
      }
      else
      {
        FUN_00294c1c(frame.slot_50, 1);
        call_ptr = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_50[0])) + 20)));
        result = FUN_dda7_001f5b54(value2, object_ptr);
        FUN_00206d70(&frame.slot_6c, result);
        FUN_002692d4(&frame.slot_68, &frame.slot_6c);
        if (call_ptr != (&frame.slot_68))
        {
          FUN_70d5_00257ad8(call_ptr, frame.slot_68);
        }
        FUN_002579ec(&frame.slot_68);
        call_ptr = (void *) (((LocalView_p2r9g_b07_00_001f68b4_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001f68b4_tmp2, frame.slot_6c) + (-0xc))));
        if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b07_00_001f68b4_tmp2, frame.slot_6c), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, frame.slot_80);
        }
      }
      temp_ptr = cursor + (*((s32 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_54)) + 20)));
      if (((void *) temp_ptr) != frame.slot_50)
      {
        FUN_b3b3_00257ad8(temp_ptr, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_50[0]));
      }
      FUN_002579ec(frame.slot_50);
      object_ptr = ((void *) object_ptr) + 1;
      cursor = cursor + 4;
    }
    while (object_ptr != ((void *) ((__INTPTR_TYPE__) 4)));
  }
  if (((void *) object) != (&frame.slot_54))
  {
    FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001f68b4_1, frame.slot_54));
  }
  FUN_002579ec(&frame.slot_54);
  return object;
}
