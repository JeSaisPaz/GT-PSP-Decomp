/* GT PSP EBOOT 0x0040d600 - leaf helper */
#include "p2r6_b16_00.h"
#include "../include/gt_fpu.h"
void fn_str_vector_m_insert_aux_0040d600(Arg0Object_15b4b6 *object, Arg2Object_afed93 *value2, Arg2Object_afed93 *value3)
{
  u8 *value2_bytes = (u8 *) value2;
  Frame_0040d600 frame;
  u32 state;
  u32 word;
  u8 *cursor;
  u32 status;
  LocalView_p2r6_b16_00_0040d600_ptr *object_ptr;
  void *scan_ptr;
  LocalView_p2r6_b16_00_0040d600_tmp6 *item_ptr;
  void *walk_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  u32 *aux_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r6_b16_00_0040d600_ptr, object->ptr_4);
  if (object_ptr != GT_LOAD_P(void, object->voidptr_8))
  {
    scan_ptr = 0;
    if (object_ptr != 0)
    {
      object_ptr->u32_4 = ((u32 *) object_ptr)[-0x17];
      object_ptr->u32_8 = ((u32 *) object_ptr)[-0x16];
      object_ptr->f32_c = GenBitsF32((u32) ((u32 *) object_ptr)[-0x15]);
      object_ptr->f32_10 = GenBitsF32((u32) ((u32 *) object_ptr)[-0x14]);
      object_ptr->f32_14 = GenBitsF32((u32) ((u32 *) object_ptr)[-0x13]);
      object_ptr->f32_18 = GenBitsF32((u32) ((u32 *) object_ptr)[-0x12]);
      object_ptr->f32_1c = GenBitsF32((u32) ((u32 *) object_ptr)[-0x11]);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cbf88);
      FUN_6c6e_0016018c(((void *) object_ptr) + 0x20, ((void *) object_ptr) + (-64));
      object_ptr->u32_30 = ((u32 *) object_ptr)[-0xc];
      FUN_6c6e_0016018c(((void *) object_ptr) + 0x40, ((void *) object_ptr) + (-32));
      object_ptr->u32_50 = ((u32 *) object_ptr)[-4];
      scan_ptr = GT_LOAD_P(LocalView_p2r6_b16_00_0040d600_ptr, object->ptr_4);
    }
    GT_STORE_P(object->ptr_4 , scan_ptr + 0x60);
    frame.slot_9c = value3->u32_4;
    frame.slot_98 = value3->u32_8;
    frame.slot_94 = value3->f32_c;
    frame.slot_90 = value3->f32_10;
    frame.slot_8c = value3->f32_14;
    frame.slot_88 = value3->f32_18;
    frame.slot_84 = value3->f32_1c;
    GT_STORE_P(frame.slot_a0 , (void *) gen_tbl_004cbf88);
    FUN_6c6e_0016018c(frame.slot_80, ((void *) value3) + 0x20);
    frame.slot_70 = value3->u32_30;
    FUN_6c6e_0016018c(frame.slot_60, ((void *) value3) + 0x40);
    cursor = (void *) GT_LOAD_P(LocalView_p2r6_b16_00_0040d600_ptr, object->ptr_4);
    frame.slot_50 = value3->u32_50;
    scan_ptr = (void *) (__INTPTR_TYPE__) (((s32) ((u32) (((cursor + (-0xc0)) - value2_bytes) >> 5) * 0xaaaaaaabu)));
    if (scan_ptr != 0)
    {
      walk_ptr = 0;
      item_ptr = (void *) (cursor + (-0x120));
      do
      {
        word = item_ptr->u32_8;
        scale_f = GenBitsF32((u32) item_ptr->u32_c);
        value_f = GenBitsF32((u32) item_ptr->u32_10);
        factor_f = GenBitsF32((u32) item_ptr->u32_14);
        ratio_f = GenBitsF32((u32) item_ptr->u32_18);
        weight_f = GenBitsF32((u32) item_ptr->u32_1c);
        *((u32 *) (cursor + (-0xbc))) = item_ptr->u32_4;
        *((u32 *) (cursor + (-0xb8))) = word;
        *((u32 *) (cursor + (-0xb4))) = gt_fpu_bits(scale_f);
        *((u32 *) (cursor + (-0xb0))) = gt_fpu_bits(value_f);
        *((u32 *) (cursor + (-0xac))) = gt_fpu_bits(factor_f);
        *((u32 *) (cursor + (-0xa8))) = gt_fpu_bits(ratio_f);
        *((u32 *) (cursor + (-0xa4))) = gt_fpu_bits(weight_f);
        if (((void *) (cursor + (-0xa0))) != ((LocalView_p2r6_b16_00_0040d600_tmp6 *) (((u8 *) item_ptr) + 0x20)))
        {
          FUN_001601c4(cursor + (-0xa0), (LocalView_p2r6_b16_00_0040d600_tmp6 *) (((u8 *) item_ptr) + 0x20));
          *((u32 *) (cursor + (-0x90))) = item_ptr->u32_30;
        }
        if (((void *) (cursor + (-0x80))) != ((LocalView_p2r6_b16_00_0040d600_tmp6 *) (((u8 *) item_ptr) + 0x40)))
        {
          FUN_001601c4(cursor + (-0x80), (LocalView_p2r6_b16_00_0040d600_tmp6 *) (((u8 *) item_ptr) + 0x40));
          *((u32 *) (cursor + (-0x70))) = item_ptr->u32_50;
        }
        walk_ptr = walk_ptr + 1;
        item_ptr = (LocalView_p2r6_b16_00_0040d600_tmp6 *) (((u8 *) item_ptr) + (-0x60));
        cursor = cursor + (-0x60);
      }
      while (walk_ptr != scan_ptr);
    }
    value2->f32_c = frame.slot_94;
    value2->f32_10 = frame.slot_90;
    value2->f32_14 = frame.slot_8c;
    value2->u32_4 = frame.slot_9c;
    value2->u32_8 = frame.slot_98;
    value2->f32_18 = frame.slot_88;
    value2->f32_1c = frame.slot_84;
    if (((void *) (value2_bytes + 0x20)) != frame.slot_80)
    {
      FUN_001601c4((Arg2Object_afed93 *) (value2_bytes + 0x20), frame.slot_80);
      value2->u32_30 = frame.slot_70;
    }
    if (((void *) (value2_bytes + 0x40)) != frame.slot_60)
    {
      FUN_001601c4((Arg2Object_afed93 *) (value2_bytes + 0x40), frame.slot_60);
      value2->u32_50 = frame.slot_50;
    }
    GT_STORE_P(frame.slot_a0 , (void *) gen_tbl_004cbf88);
    FUN_001d2684(&frame.slot_a0);
    return;
  }
  state = ((s32) ((u32) ((((u8 *) object_ptr) - ((u8 *) GT_LOAD_P(LocalView_p2r6_b16_00_0040d600_tmp6, object->ptr_0))) >> 5) * 0xaaaaaaabu));
  if (state == 0x2aaaaaa)
  {
    state = FUN_73c9_00356ddc(gen_str_004a4f14);
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    frame.slot_40 = -0x40;
    if (status < state)
      goto label_1;
  }
  frame.slot_40 = status * 0x60;
  label_1:
  scan_ptr = FUN_00257c20(frame.slot_40, 4);

  object_ptr = FUN_003e3bdc(GT_LOAD_P(LocalView_p2r6_b16_00_0040d600_tmp6, object->ptr_0), value2, scan_ptr, frame.slot_ae);
  if (object_ptr != 0)
  {
    word = value3->u32_8;
    scale_f = value3->f32_c;
    value_f = value3->f32_10;
    factor_f = value3->f32_14;
    ratio_f = value3->f32_18;
    weight_f = value3->f32_1c;
    object_ptr->u32_4 = value3->u32_4;
    object_ptr->u32_8 = word;
    object_ptr->f32_c = scale_f;
    object_ptr->f32_10 = value_f;
    object_ptr->f32_14 = factor_f;
    object_ptr->f32_18 = ratio_f;
    object_ptr->f32_1c = weight_f;
    GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cbf88);
    FUN_6c6e_0016018c((LocalView_p2r6_b16_00_0040d600_ptr *) (((u8 *) object_ptr) + 32), (Arg2Object_afed93 *) (((u8 *) value3) + 0x20));
    object_ptr->u32_30 = value3->u32_30;
    FUN_6c6e_0016018c(((u8 *) object_ptr) + 0x40, ((Arg2Object_afed93 *) ((void *) value3 + 0x40)));
    object_ptr->u32_50 = value3->u32_50;
  }
  aux_ptr = FUN_003e3bdc(value2, GT_LOAD_P(LocalView_p2r6_b16_00_0040d600_ptr, object->ptr_4), ((void *) object_ptr) + 0x18, &frame.slot_af);
  FUN_003e19d4(GT_LOAD_P(LocalView_p2r6_b16_00_0040d600_tmp6, object->ptr_0), GT_LOAD_P(LocalView_p2r6_b16_00_0040d600_ptr, object->ptr_4), &frame.slot_b0);
  item_ptr = GT_LOAD_P(LocalView_p2r6_b16_00_0040d600_tmp6, object->ptr_0);
  if (item_ptr != 0)
  {
    thunk_FUN_2d65_00257c54(item_ptr, ((((u8 *) GT_LOAD_P(void, object->voidptr_8)) - ((u8 *) item_ptr)) >> 5) << 5, 4);
  }
  GT_STORE_P(object->ptr_4 , (void *) aux_ptr);
  GT_STORE_P(object->ptr_8 , scan_ptr + frame.slot_40);
  GT_STORE_P(object->ptr_0 , scan_ptr);
  return;
}
