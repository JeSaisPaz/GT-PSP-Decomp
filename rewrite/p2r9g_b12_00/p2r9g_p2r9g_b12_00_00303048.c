/* GT PSP EBOOT 0x00303048 - leaf helper */
#include "p2r9g_b12_00.h"
s32 p2r9g_p2r9g_b12_00_00303048(float value, float value2, void *value3, u32 value4, Arg4Object_4092c2 *value5, s32 value6, s32 value7, u32 value8, s32 value9)
{
  u64 pair_fc;
  Frame_00303048 frame;
  void *aux_ptr;
  LocalView_p2r9g_b12_00_00303048_ptr *object_ptr;
  LocalView_p2r9g_b12_00_00303048_ptr2 *item_ptr;
  LocalView_p2r9g_b12_00_00303048_tmp2 *node_ptr;
  LocalView_p2r9g_b12_00_00303048_ptr3 *record_ptr;
  float value_f;
  float scale_f;
  void *temp_ptr;
  void *call_ptr;
  scale_f = 0.0f;
  frame.slot_58 = value4;
  frame.slot_54 = value8;
  frame.slot_50 = value9;
  call_ptr = (void *) FUN_00446c68(((void *) value5) + 0x24);
  frame.slot_60 = FUN_00302c10(value, value2, value3, frame.slot_58, value5, value6, value7, frame.slot_54, frame.slot_50);
  record_ptr = (void *) (((u8 *) value3) + (frame.slot_60 * 0x70));
  FUN_0030162c(value5, &frame.slot_e4, &frame.slot_d8);
  frame.slot_70 = FUN_15ba_003d8cb8(((void *) value5) + 0xc, value5);
  GT_STORE_P(frame.slot_5c , (void *) (((void *) value5) + 0x18));
  frame.slot_4c = frame.slot_60 * 4;
  node_ptr = ((void *) value5) + frame.slot_4c;
  frame.slot_ec = frame.slot_70;
  FUN_2d65_003aa2fc(frame.slot_cc, (s32) frame.slot_70, (s32) (((u64) frame.slot_70) >> 0x20));
  frame.slot_f4 = FUN_15ba_003d8cb8(GT_LOAD_P(void, frame.slot_5c), call_ptr);
  frame.slot_70 = frame.slot_f4;
  FUN_2d65_003aa2fc(frame.slot_c0, (s32) frame.slot_f4, (s32) (((u64) frame.slot_f4) >> 0x20));
  frame.slot_10c = FUN_3db4_003d8cb8(frame.slot_c0, value7 + 0x20);
  frame.slot_70 = frame.slot_10c;
  frame.slot_104 = FUN_00446c70(&frame.slot_10c, value6 + 0x20);
  frame.slot_70 = frame.slot_104;
  pair_fc = FUN_00446cac(&frame.slot_104, frame.slot_cc);
  GT_STORE_P(frame.slot_fc , (LocalView_p2r9g_b12_00_00303048_ptr *) gt_ptr_from_u32((u32) pair_fc));
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00303048_ptr, frame.slot_fc);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00303048_ptr2, object_ptr->ptr_0);
  frame.slot_70 = pair_fc;
  FUN_003aa2fc(frame.slot_84, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
  FUN_6769_003a8428(frame.slot_90, frame.slot_84, GT_LOAD_P(void, object_ptr->voidptr_4));
  FUN_003a8428(frame.slot_b4, frame.slot_90, (u32) GenLoadLE(&frame.slot_fc, 4, 4));
  record_ptr->u32_8 = frame.slot_dc;
  record_ptr->u32_0 = frame.slot_e4;
  record_ptr->u32_4 = frame.slot_e0;
  frame.slot_114 = FUN_003aa264(frame.slot_cc, &frame.slot_e4);
  frame.slot_70 = frame.slot_114;
  FUN_003aa2b0(((void *) record_ptr) + 0xc, (s32) frame.slot_114, (s32) (((u64) frame.slot_114) >> 0x20));
  call_ptr = (void *) FUN_00442d64(&frame.slot_e4);
  FUN_003aa364(((void *) record_ptr) + 0x18, call_ptr);
  frame.slot_11c = FUN_003aa264(frame.slot_c0, &frame.slot_e4);
  frame.slot_70 = frame.slot_11c;
  item_ptr = (void *) FUN_00446cc8(&frame.slot_11c);
  FUN_348b_003aa2b0(frame.slot_84, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
  FUN_6c6e_003aa364((LocalView_p2r9g_b12_00_00303048_ptr3 *) (((u8 *) record_ptr) + 36), frame.slot_84);
  aux_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_34);
  record_ptr->u32_68 = 0xff7fffff;
  GT_STORE_P(record_ptr->ptr_60 , (void *) aux_ptr);
  call_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(thunk_FUN_003b7e94(frame.slot_b4, &frame.slot_e4)));
  call_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_05a0_003021d8(value, value2, gt_fpu_from_bits(gt_u32_from_ptr(call_ptr)), record_ptr, value6, value7)));
  GT_STORE_P(record_ptr->ptr_64 , (void *) call_ptr);
  record_ptr->u32_6c = (((frame.slot_54 & 0x3ff) << 0xc) | 0xfff) | (frame.slot_50 << 0x16);
  FUN_00302978(record_ptr, value6, value7, frame.slot_58);
  record_ptr->u32_70 = frame.slot_d8;
  record_ptr->u32_78 = frame.slot_d0;
  record_ptr->u32_74 = frame.slot_d4;
  frame.slot_124 = FUN_003aa264(frame.slot_cc, &frame.slot_d8);
  frame.slot_70 = frame.slot_124;
  FUN_003aa2b0((LocalView_p2r9g_b12_00_00303048_ptr3 *) (((u8 *) record_ptr) + 124), (s32) frame.slot_124, (s32) (((u64) frame.slot_124) >> 0x20));
  call_ptr = (void *) FUN_00442d64(&frame.slot_d8);
  FUN_003aa364((LocalView_p2r9g_b12_00_00303048_ptr3 *) (((u8 *) record_ptr) + 136), call_ptr);
  frame.slot_12c = FUN_003aa264(frame.slot_c0, &frame.slot_d8);
  frame.slot_70 = frame.slot_12c;
  item_ptr = (void *) FUN_00446cc8(&frame.slot_12c);
  FUN_348b_003aa2b0(frame.slot_84, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
  FUN_6c6e_003aa364((LocalView_p2r9g_b12_00_00303048_ptr3 *) (((u8 *) record_ptr) + 148), frame.slot_84);
  aux_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_38);
  record_ptr->u32_d8 = 0xff7fffff;
  GT_STORE_P(record_ptr->ptr_d0 , (void *) aux_ptr);
  call_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(thunk_FUN_003b7e94(frame.slot_b4, &frame.slot_d8)));
  call_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_05a0_003021d8(value, value2, gt_fpu_from_bits(gt_u32_from_ptr(call_ptr)), (LocalView_p2r9g_b12_00_00303048_ptr3 *) (((u8 *) record_ptr) + 112), value6, value7)));
  GT_STORE_P(record_ptr->ptr_d4 , (void *) call_ptr);
  record_ptr->u32_dc = (((frame.slot_54 & 0x3ff) << 0xc) | 0xfff) | (frame.slot_50 << 0x16);
  FUN_00302978((LocalView_p2r9g_b12_00_00303048_ptr3 *) (((u8 *) record_ptr) + 112), value6, value7, frame.slot_58);
  value_f = value5->f32_30;
  if (value_f == scale_f)
  {
    frame.slot_60 = frame.slot_60 + 2;
    *((float *) ((((u8 *) value5) + (frame.slot_60 * 4)) + 0x34)) = scale_f;
  }
  else
  {
    frame.slot_134 = FUN_15ba_003d8cb8(GT_LOAD_P(void, frame.slot_5c), &frame.slot_d8);
    frame.slot_70 = frame.slot_134;
    FUN_2d65_003aa2fc(frame.slot_a8, (s32) frame.slot_134, (s32) (((u64) frame.slot_134) >> 0x20));
    if (value_f < scale_f)
    {
      value_f = GenNegF(value_f);
      call_ptr = (void *) FUN_00442d64(&frame.slot_e4);
      FUN_003aa364(&frame.slot_9c, call_ptr);
    }
    else
    {
      frame.slot_9c = frame.slot_e4;
      frame.slot_94 = frame.slot_dc;
      frame.slot_98 = frame.slot_e0;
    }
    record_ptr->u32_e0 = frame.slot_9c;
    record_ptr->u32_e8 = frame.slot_94;
    record_ptr->u32_e4 = frame.slot_98;
    frame.slot_13c = FUN_003aa264(frame.slot_a8, &frame.slot_9c);
    frame.slot_70 = frame.slot_13c;
    FUN_003aa2b0((LocalView_p2r9g_b12_00_00303048_ptr3 *) (((u8 *) record_ptr) + 236), (s32) frame.slot_13c, (s32) (((u64) frame.slot_13c) >> 0x20));
    call_ptr = (void *) FUN_00442d64(&frame.slot_9c);
    FUN_003aa364((LocalView_p2r9g_b12_00_00303048_ptr3 *) (((u8 *) record_ptr) + 248), call_ptr);
    frame.slot_144 = FUN_003aa264(frame.slot_a8, &frame.slot_9c);
    frame.slot_70 = frame.slot_144;
    item_ptr = (void *) FUN_00446cc8(&frame.slot_144);
    FUN_348b_003aa2b0(frame.slot_84, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
    FUN_6c6e_003aa364((LocalView_p2r9g_b12_00_00303048_ptr3 *) (((u8 *) record_ptr) + 260), frame.slot_84);
    record_ptr->u32_140 = *((u32 *) (((void *) (frame.slot_4c + value5)) + 0x3c));
    record_ptr->u32_148 = 0;
    call_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_1554_003021d8(value, value2, value_f, ((u8 *) record_ptr) + 0xe0, value6, value7)));
    GT_STORE_P(record_ptr->ptr_144 , (void *) call_ptr);
    record_ptr->u32_14c = (((frame.slot_54 & 0x3ff) << 0xc) | 0xfff) | (frame.slot_50 << 0x16);
    FUN_00302978(((u8 *) record_ptr) + 0xe0, value6, value7, frame.slot_58);
    frame.slot_60 = frame.slot_60 + 3;
  }
  return frame.slot_60;
}
