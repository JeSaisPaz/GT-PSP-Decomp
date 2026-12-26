/* GT PSP EBOOT 0x003f1120 - leaf helper */
#include "p2r9g_b15_00.h"
#include "../include/gt_fpu.h"
void fn_str_vector_m_insert_aux_003f1120(Arg0Object_792282 *object, Arg2Object_70d363 *value2, Arg2Object_70d363 *value3)
{
  Frame_003f1120 frame;
  u32 state;
  s32 offset;
  u8 *cursor;
  float value_f;
  LocalView_p2r9g_b15_00_003f1120_ptr *object_ptr;
  u8 *scan_ptr;
  u32 status;
  LocalView_p2r9g_b15_00_003f1120_ptr2 *item_ptr;
  s32 delta;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  u32 *aux_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f1120_ptr, object->ptr_4);
  if (object_ptr != GT_LOAD_P(void, object->voidptr_8))
  {
    scan_ptr = 0;
    if (object_ptr != 0)
    {
      object_ptr->u32_4 = ((u32 *) object_ptr)[-9];
      object_ptr->u32_8 = ((u32 *) object_ptr)[-8];
      object_ptr->f32_c = GenBitsF32((u32) ((u32 *) object_ptr)[-7]);
      object_ptr->f32_10 = GenBitsF32((u32) ((u32 *) object_ptr)[-6]);
      object_ptr->f32_14 = GenBitsF32((u32) ((u32 *) object_ptr)[-5]);
      object_ptr->f32_18 = GenBitsF32((u32) ((u32 *) object_ptr)[-4]);
      object_ptr->f32_1c = GenBitsF32((u32) ((u32 *) object_ptr)[-3]);
      GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) gen_tbl_004ca6e0));
      object_ptr->f32_24 = GenBitsF32((u32) ((u32 *) object_ptr)[-1]);
      object_ptr->f32_20 = GenBitsF32((u32) ((u32 *) object_ptr)[-2]);
      scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f1120_ptr, object->ptr_4);
    }
    offset = ((s32) ((u32) (((scan_ptr + (-0x28)) - ((u8 *) value2)) >> 3) * 0xcccccccdu));
    GT_STORE_P(object->ptr_4 , (void *) (scan_ptr + 0x28));
    frame.slot_48 = value3->u32_4;
    frame.slot_44 = value3->u32_8;
    frame.slot_40 = value3->f32_c;
    frame.slot_3c = value3->f32_10;
    frame.slot_38 = value3->f32_14;
    frame.slot_34 = value3->f32_18;
    frame.slot_30 = value3->f32_1c;
    frame.slot_28 = value3->f32_24;
    frame.slot_2c = value3->f32_20;
    if (0 < offset)
    {
      item_ptr = (void *) (scan_ptr + (-0x30));
      delta = 0;
      object_ptr = (void *) (scan_ptr + (-8));
      cursor = scan_ptr + (-0x28);
      do
      {
        ratio_f = gt_fpu_from_bits(*((u32 *) (cursor + (-0x1c))));
        scale_f = gt_fpu_from_bits(*((u32 *) (cursor + (-0x18))));
        value_f = gt_fpu_from_bits(*((u32 *) (cursor + (-0x20))));
        weight_f = gt_fpu_from_bits(*((u32 *) (cursor + (-0x14))));
        factor_f = gt_fpu_from_bits(*((u32 *) (cursor + (-0x10))));
        delta_f = gt_fpu_from_bits(*((u32 *) (cursor + (-0xc))));
        *((u32 *) (scan_ptr + (-0x24))) = *((u32 *) (cursor + (-0x24)));
        delta = delta + 1;
        *((u32 *) (scan_ptr + (-0x20))) = gt_fpu_bits(value_f);
        *((u32 *) (scan_ptr + (-0x1c))) = gt_fpu_bits(ratio_f);
        *((u32 *) (scan_ptr + (-0x18))) = gt_fpu_bits(scale_f);
        *((u32 *) (scan_ptr + (-0x14))) = gt_fpu_bits(weight_f);
        *((u32 *) (scan_ptr + (-0x10))) = gt_fpu_bits(factor_f);
        *((u32 *) (scan_ptr + (-0xc))) = gt_fpu_bits(delta_f);
        scale_f = GenBitsF32((u32) item_ptr->u32_0);
        value_f = GenBitsF32((u32) item_ptr->u32_4);
        item_ptr = ((void *) item_ptr) + (-40);
        object_ptr->u32_0 = gt_fpu_bits(scale_f);
        object_ptr->u32_4 = gt_fpu_bits(value_f);
        object_ptr = ((void *) object_ptr) + (-40);
        scan_ptr = scan_ptr + (-0x28);
        cursor = cursor + (-0x28);
      }
      while (delta != offset);
    }
    value2->f32_c = frame.slot_40;
    value2->u32_4 = frame.slot_48;
    value2->f32_10 = frame.slot_3c;
    value2->f32_14 = frame.slot_38;
    value2->f32_18 = frame.slot_34;
    value2->u32_8 = frame.slot_44;
    value2->f32_1c = frame.slot_30;
    GT_STORE_P(frame.slot_4c , (void *) gen_tbl_004ca6e0);
    value2->f32_24 = frame.slot_28;
    value2->f32_20 = frame.slot_2c;
    FUN_001d2684(&frame.slot_4c);
    return;
  }
  state = ((s32) ((u32) ((((s32) ((__INTPTR_TYPE__) object_ptr)) - object->s32_0) >> 3) * 0xcccccccdu));
  if (state == 0x6666666)
  {
    state = FUN_73c9_00356ddc(gen_str_004a0b44);
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    scan_ptr = (u8 *) ((__INTPTR_TYPE__) (-0x10));
    if (status < state)
      goto label_1;
  }
  scan_ptr = (u8 *) ((__INTPTR_TYPE__) (status * 0x28));
  label_1:
  offset = FUN_23e6_00257c20(scan_ptr, 4);

  object_ptr = (void *) FUN_003e2bd4(object->s32_0, value2, offset, frame.slot_4e);
  if (object_ptr != 0)
  {
    ratio_f = value3->f32_c;
    scale_f = value3->f32_10;
    value_f = GenBitsF32((u32) value3->u32_8);
    weight_f = value3->f32_14;
    factor_f = value3->f32_18;
    delta_f = value3->f32_1c;
    object_ptr->u32_4 = value3->u32_4;
    object_ptr->u32_8 = gt_fpu_bits(value_f);
    object_ptr->f32_c = ratio_f;
    object_ptr->f32_10 = scale_f;
    object_ptr->f32_14 = weight_f;
    object_ptr->f32_18 = factor_f;
    object_ptr->f32_1c = delta_f;
    value_f = value3->f32_24;
    scale_f = value3->f32_20;
    GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) gen_tbl_004ca6e0));
    object_ptr->f32_20 = scale_f;
    object_ptr->f32_24 = value_f;
  }
  aux_ptr = (void *) FUN_9ca3_003e2bd4(value2, GT_LOAD_P(LocalView_p2r9g_b15_00_003f1120_ptr, object->ptr_4), ((void *) object_ptr) + 0x28, &frame.slot_4f);
  FUN_fixc9b04e_003e193c(GT_LOAD_P(void, object->voidptr_0), GT_LOAD_P(LocalView_p2r9g_b15_00_003f1120_ptr, object->ptr_4), &frame.slot_50);
  delta = object->s32_0;
  if (delta != 0)
  {
    thunk_FUN_38c7_00331254(delta, ((((s32) ((__INTPTR_TYPE__) object->s32_8)) - delta) >> 3) << 3, 4);
  }
  GT_STORE_P(object->ptr_8 , (void *) (offset + scan_ptr));
  GT_STORE_P(object->ptr_4 , (void *) aux_ptr);
  object->s32_0 = offset;
  return;
}
