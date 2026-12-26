/* GT PSP EBOOT 0x001f6424 - leaf helper */
#include "p2r9g_b07_00.h"
void *p2r9g_p2r9g_b07_00_001f6424(void *value, Arg1Object_49e88a *object2)
{
  Frame_001f6424 frame;
  void *cursor;
  s32 offset;
  void *scan_ptr;
  s32 state;
  LocalView_p2r9g_b07_00_001f6424_obj1 *object_ptr;
  u32 *aux_ptr;
  void *walk_ptr;
  LocalView_p2r9g_b07_00_001f6424_ptr3 *item_ptr;
  s32 status;
  float *temp_ptr;
  float value_f;
  Vtable_001f6424_tmp *record_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a4610);
  }
  GT_LOAD_FN(Vcall_001f6424_1, GT_LOAD_P(Vtable_001f6424_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_ac, object_ptr, 0);
  if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj2, frame.slot_ac) == 0)
  {
    FUN_00257b7c(gen_str_004a4610);
    cursor = 0;
  }
  record_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj2, frame.slot_ac)->voidptr_0);
  cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001f6424_2, record_ptr->ptr_78)(GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj2, frame.slot_ac)));
  FUN_002579ec(&frame.slot_ac);
  if (cursor == 0)
  {
    frame.slot_60[0] = 1.0f;
    frame.slot_50 = 0xffffffff;
    frame.slot_54 = 0x3f800000;
    frame.slot_58 = 0x3f800000;
    frame.slot_60[1] = 1.0f;
    cursor = 0;
    temp_ptr = (void *) frame.slot_60;
    do
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, object2->ptr_0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a4610);
      }
      walk_ptr = cursor + 1;
      GT_LOAD_FN(Vcall_001f6424_1, GT_LOAD_P(Vtable_001f6424_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_b0, object_ptr, cursor);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_b0);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_b0) == 0)
      {
        FUN_00257b7c(gen_str_004a4610);
      }
      cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001f6424_2, GT_LOAD_P(Vtable_001f6424_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr));
      value_f = 0.0f;
      if (((s32) ((__UINTPTR_TYPE__) cursor)) < 0)
      {
        label_1:
        value_f = GenDivF(value_f, 255.0f);

      }
      else
      {
        if (((s32) (((u32) ((__UINTPTR_TYPE__) cursor)))) < 0x100)
        {
          value_f = (float) ((__INTPTR_TYPE__) cursor);
          goto label_1;
        }
        value_f = 1.0f;
      }
      *temp_ptr = value_f;
      FUN_002579ec(&frame.slot_b0);
      temp_ptr = (float *) (((u8 *) temp_ptr) + 4);
      cursor = walk_ptr;
    }
    while (walk_ptr != ((void *) ((__INTPTR_TYPE__) 4)));
    FUN_001f5d80(value, frame.slot_60);
  }
  else
  {
    frame.slot_60[0] = 0.0f;
    cursor = 0;
    walk_ptr = 0;
    frame.slot_60[1] = 0.0f;
    frame.slot_58 = 0;
    frame.slot_60[0] = gt_fpu_from_bits(gt_u32_from_ptr(fn_str_pdi_ablock_00331840(0x10, 0x80)));
    frame.slot_58 = (s32) gt_fpu_bits(frame.slot_60[0]) + 0x80;
    frame.slot_a0 = 0x3f800000;
    frame.slot_90 = 0xffffffff;
    frame.slot_94 = 0x3f800000;
    frame.slot_98 = 0x3f800000;
    frame.slot_9c = 0x3f800000;
    frame.slot_60[1] = frame.slot_60[0];
    FUN_003e2028(gt_ptr_from_u32(gt_fpu_bits(frame.slot_60[0])), 4, &frame.slot_a0, frame.slot_be);
    frame.slot_60[1] = gt_fpu_from_bits((s32) gt_fpu_bits(frame.slot_60[0]) + 0x80);
    do
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, object2->ptr_0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a4610);
        offset = 0;
      }
      else
      {
        offset = GT_LOAD_P(Vtable_001f6424_ptr, object_ptr->ptr_0);
      }
      GT_LOAD_FN(Vcall_001f6424_1, GT_LOAD_P(Vtable_001f6424_ptr, *(GT_PTR32(Vtable_001f6424_ptr) *) object_ptr)->ptr_84)(frame.slot_a8, object_ptr, cursor);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_a8[0]);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_a8[0]) == 0)
      {
        FUN_00257b7c(gen_str_004a4610);
        offset = 0;
      }
      else
      {
        offset = GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_a8[0])->u32_0;
      }
      offset = GT_LOAD_FN(Vcall_001f6424_3, GT_LOAD_P(Vtable_001f6424_ptr, *(GT_PTR32(Vtable_001f6424_ptr) *) object_ptr)->ptr_7c)(object_ptr);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_a8[0]);
      if (offset == 1)
      {
        item_ptr = walk_ptr + (s32) gt_fpu_bits(frame.slot_60[0]);
        if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_a8[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a4610);
        }
        GT_LOAD_FN(Vcall_001f6424_1, GT_LOAD_P(Vtable_001f6424_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_b8, object_ptr, 0);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_b8);
        if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_b8) == 0)
        {
          FUN_00257b7c(gen_str_004a4610);
          offset = 0;
        }
        else
        {
        }
        GT_LOAD_FN(Vcall_001f6424_4, GT_LOAD_P(Vtable_001f6424_ptr, *(GT_PTR32(Vtable_001f6424_ptr) *) object_ptr)->ptr_c)(&frame.slot_b4, object_ptr);
        FUN_002070cc(frame.slot_80, &frame.slot_b4);
        if (((void *) item_ptr) != frame.slot_80)
        {
          FUN_6c6e_001601c4(item_ptr, frame.slot_80);
          item_ptr->u32_10 = frame.slot_70;
        }
        aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_b4) + (-0xc));
        if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_b4), gen_arru32_00570fd0))
        {
          FUN_0038142c(aux_ptr, &frame.slot_bf);
        }
        FUN_002579ec(&frame.slot_b8);
      }
      else
      {
        if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_a8[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a4610);
          offset = 0;
        }
        else
        {
          offset = GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_a8[0])->u32_0;
        }
        offset = GT_LOAD_FN(Vcall_001f6424_3, GT_LOAD_P(Vtable_001f6424_ptr, *(GT_PTR32(Vtable_001f6424_ptr) *) object_ptr)->ptr_7c)(object_ptr);
        if (offset == 4)
        {
          offset = 0;
          do
          {
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_a8[0]);
            scan_ptr = (s32) gt_fpu_bits(frame.slot_60[0]) + walk_ptr;
            if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_a8[0]) == 0)
            {
              FUN_00257b7c(gen_str_004a4610);
            }
            status = offset + 1;
            GT_LOAD_FN(Vcall_001f6424_1, GT_LOAD_P(Vtable_001f6424_ptr, object_ptr->ptr_0)->ptr_84)(&frame.slot_bc, object_ptr, offset);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_bc);
            if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f6424_obj1, frame.slot_bc) == 0)
            {
              FUN_00257b7c(gen_str_004a4610);
            }
            state = GT_LOAD_FN(Vcall_001f6424_2, GT_LOAD_P(Vtable_001f6424_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
            value_f = 0.0f;
            if (state < 0)
            {
              label_2:
              value_f = GenDivF(value_f, 255.0f);

            }
            else
            {
              if (state < 0x100)
              {
                value_f = gt_fpu_cvt_s_w(state);
                goto label_2;
              }
              value_f = 1.0f;
            }
            *((float *) (scan_ptr + (offset * 4))) = value_f;
            FUN_002579ec(&frame.slot_bc);
            offset = status;
          }
          while (status != 4);
        }
      }
      FUN_002579ec(frame.slot_a8);
      cursor = cursor + 1;
      walk_ptr = walk_ptr + 0x20;
    }
    while (cursor != ((void *) ((__INTPTR_TYPE__) 4)));
    FUN_001f6398(value, frame.slot_60);
    /* FUN_001f6398 stores the vector's begin/end pointer bits in slot_60 */
    FUN_003e1888(*((u32 *) &frame.slot_60[0]), *((u32 *) &frame.slot_60[1]), &frame.slot_c0);
    if ((*((s32 *) &frame.slot_60[0])) != 0)
    {
      FUN_00331254(*((s32 *) &frame.slot_60[0]));
    }
  }
  return value;
}
