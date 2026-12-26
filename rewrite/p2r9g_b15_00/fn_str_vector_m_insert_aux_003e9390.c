/* GT PSP EBOOT 0x003e9390 - leaf helper */
#include "p2r9g_b15_00.h"
#include "../include/gt_fpu.h"
void fn_str_vector_m_insert_aux_003e9390(Arg0Object_8f2ceb *object, Arg2Object_cafcb8 *value2, Arg2Object_cafcb8 *value3)
{
  Frame_003e9390 frame;
  u32 state;
  void *aux_ptr;
  u32 word;
  u32 status;
  u32 *cursor;
  void *scan_ptr;
  LocalView_p2r9g_b15_00_003e9390_ptr2 *object_ptr;
  u8 *walk_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e9390_ptr2, object->ptr_4);
  if (object_ptr != GT_LOAD_P(void, object->voidptr_8))
  {
    walk_ptr = 0;
    if (object_ptr != 0)
    {
      object_ptr->u32_4 = ((u32 *) object_ptr)[-0xb];
      object_ptr->f32_2c = GenBitsF32((u32) ((u32 *) object_ptr)[-1]);
      object_ptr->u32_8 = ((u32 *) object_ptr)[-10];
      object_ptr->f32_c = GenBitsF32((u32) ((u32 *) object_ptr)[-9]);
      object_ptr->f32_10 = GenBitsF32((u32) ((u32 *) object_ptr)[-8]);
      object_ptr->f32_14 = GenBitsF32((u32) ((u32 *) object_ptr)[-7]);
      object_ptr->f32_18 = GenBitsF32((u32) ((u32 *) object_ptr)[-6]);
      object_ptr->f32_1c = GenBitsF32((u32) ((u32 *) object_ptr)[-5]);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c9e00);
      object_ptr->f32_20 = GenBitsF32((u32) ((u32 *) object_ptr)[-4]);
      object_ptr->f32_24 = GenBitsF32((u32) ((u32 *) object_ptr)[-3]);
      object_ptr->f32_28 = GenBitsF32((u32) ((u32 *) object_ptr)[-2]);
      walk_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e9390_ptr2, object->ptr_4);
    }
    aux_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) (((walk_ptr + (-0x30)) - ((u8 *) value2)) >> 4) * 0xaaaaaaabu))));
    GT_STORE_P(object->ptr_4 , (void *) (walk_ptr + 0x30));
    frame.slot_30 = value3->f32_2c;
    frame.slot_3c = value3->f32_20;
    frame.slot_38 = value3->f32_24;
    frame.slot_34 = value3->f32_28;
    frame.slot_58 = value3->u32_4;
    frame.slot_54 = value3->u32_8;
    frame.slot_50 = value3->f32_c;
    frame.slot_4c = value3->f32_10;
    frame.slot_48 = value3->f32_14;
    frame.slot_44 = value3->f32_18;
    frame.slot_40 = value3->f32_1c;
    if (aux_ptr != 0)
    {
      scan_ptr = 0;
      object_ptr = (void *) (walk_ptr + (-4));
      cursor = (void *) (walk_ptr + 0x2c);
      do
      {
        scale_f = GenBitsF32((u32) ((u32 *) object_ptr)[-0x14]);
        value_f = GenBitsF32((u32) ((u32 *) object_ptr)[-0x13]);
        word = ((u32 *) object_ptr)[-0x15];
        factor_f = GenBitsF32((u32) ((u32 *) object_ptr)[-0x12]);
        ratio_f = GenBitsF32((u32) ((u32 *) object_ptr)[-0x11]);
        weight_f = GenBitsF32((u32) ((u32 *) object_ptr)[-0x10]);
        cursor[-0x16] = ((u32 *) object_ptr)[-0x16];
        scan_ptr = scan_ptr + 1;
        cursor[-0x15] = word;
        cursor[-0x14] = gt_fpu_bits(scale_f);
        cursor[-0x13] = gt_fpu_bits(value_f);
        cursor[-0x12] = gt_fpu_bits(factor_f);
        cursor[-0x11] = gt_fpu_bits(ratio_f);
        cursor[-0x10] = gt_fpu_bits(weight_f);
        cursor[-0xf] = ((u32 *) object_ptr)[-0xf];
        cursor[-0xe] = ((u32 *) object_ptr)[-0xe];
        cursor[-0xd] = ((u32 *) object_ptr)[-0xd];
        cursor[-0xc] = ((u32 *) object_ptr)[-0xc];
        object_ptr = ((void *) object_ptr) + (-48);
        cursor = (u32 *) (((u8 *) cursor) + (-48));
      }
      while (scan_ptr != aux_ptr);
    }
    value2->f32_c = frame.slot_50;
    value2->u32_4 = frame.slot_58;
    value2->f32_10 = frame.slot_4c;
    value2->f32_14 = frame.slot_48;
    value2->u32_8 = frame.slot_54;
    value2->f32_18 = frame.slot_44;
    value2->f32_1c = frame.slot_40;
    value2->f32_20 = frame.slot_3c;
    value2->f32_24 = frame.slot_38;
    value2->f32_28 = frame.slot_34;
    value2->f32_2c = frame.slot_30;
    GT_STORE_P(frame.slot_5c , (void *) gen_tbl_004c9e00);
    FUN_001d2684(&frame.slot_5c);
    return;
  }
  state = ((s32) ((u32) ((((u8 *) object_ptr) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e9390_ptr2, object->ptr_0))) >> 4) * 0xaaaaaaabu));
  if (state == 0x5555555)
  {
    state = FUN_73c9_00356ddc(gen_str_0049eda8);
  }
  status = 1;
  if (state != 0)
  {
    status = state << 1;
    walk_ptr = (u8 *) ((__INTPTR_TYPE__) (-0x10));
    if (status < state)
      goto label_1;
  }
  walk_ptr = (u8 *) ((__INTPTR_TYPE__) (status * 0x30));
  label_1:
  aux_ptr = (void *) fn_str_pdi_ablock_dcd8_00331840(0x10, walk_ptr);

  object_ptr = (void *) FUN_003e24bc(GT_LOAD_P(LocalView_p2r9g_b15_00_003e9390_ptr2, object->ptr_0), value2, aux_ptr, frame.slot_5e);
  if (object_ptr != 0)
  {
    scale_f = value3->f32_c;
    value_f = value3->f32_10;
    word = value3->u32_8;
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
    GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c9e00);
    object_ptr->f32_20 = value3->f32_20;
    object_ptr->f32_24 = value3->f32_24;
    object_ptr->f32_28 = value3->f32_28;
    object_ptr->f32_2c = value3->f32_2c;
  }
  scan_ptr = (void *) FUN_003e24bc(value2, GT_LOAD_P(LocalView_p2r9g_b15_00_003e9390_ptr2, object->ptr_4), ((void *) object_ptr) + 0x30, &frame.slot_5f);
  FUN_e505_003e18f0(GT_LOAD_P(LocalView_p2r9g_b15_00_003e9390_ptr2, object->ptr_0), GT_LOAD_P(LocalView_p2r9g_b15_00_003e9390_ptr2, object->ptr_4), &frame.slot_60);
  if (GT_LOAD_P(LocalView_p2r9g_b15_00_003e9390_ptr2, object->ptr_0) != 0)
  {
    FUN_5ca4_fix386d13_00331254(GT_LOAD_P(LocalView_p2r9g_b15_00_003e9390_ptr2, object->ptr_0));
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) aux_ptr) + (u32) (__UINTPTR_TYPE__) walk_ptr))));
  GT_STORE_P(object->ptr_4 , (void *) scan_ptr);
  GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
  return;
}
