/* GT PSP EBOOT 0x002ef300 - leaf helper */
#include "p2r5_b11_00.h"
void p2r5_p2r5_b11_00_002ef300(Arg0Object_bd68d8 *value, Arg1Object_e9a048 *object2, void *value3, u32 *object4, u32 value5)
{
  u8 *value_bytes = (u8 *) value;
  Frame_002ef300 frame;
  u8 word;
  u32 data_word;
  LocalView_p2r5_b11_00_002ef300_tmp2 *object_ptr;
  LocalView_p2r5_b11_00_002ef300_ptr *item_ptr;
  LocalView_p2r5_b11_00_002ef300_fval *node_ptr;
  u32 offset;
  float *aux_ptr;
  s32 delta;
  u32 distance;
  LocalView_p2r5_b11_00_002ef300_ptr2 *record_ptr;
  s32 stride;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  stride = 4;
  GT_STORE_P(frame.slot_50 , (void *) object4);
  frame.slot_4c = value5;
  GT_LOAD_FN(Vcall_002ef300_1, GT_LOAD_P(Vtable_002ef300_object2, object2->ptr_0)->ptr_c)(frame.slot_150, object2, value3, object4, gt_ptr_from_u32(value5));
  thunk_FUN_0034cd70(frame.slot_150);
  GT_LOAD_FN(Vcall_002ef300_2, GT_LOAD_P(Vtable_002ef300_object2, object2->ptr_0)->ptr_8)(frame.slot_190, object2);
  FUN_0034a734(&value->f32_20, frame.slot_190);
  level_f = GenDivF(1.0f, value->f32_34);
  rate_f = GenDivF(1.0f, value->f32_20);
  frame.slot_1e4 = frame.slot_120;
  frame.slot_1e0 = GenBitsF32((u32) frame.slot_11c);
  frame.slot_1dc = GenBitsF32((u32) frame.slot_118);
  frame.slot_1d8 = frame.slot_140;
  frame.slot_1d4 = frame.slot_13c;
  frame.slot_1d0 = frame.slot_138;
  frame.slot_1cc = frame.slot_130;
  frame.slot_1c8 = frame.slot_12c;
  frame.slot_1c4 = frame.slot_128;
  frame.slot_230[0] = rate_f;
  frame.slot_230[1] = level_f;
  do
  {
    frame.slot_1bc = frame.slot_1e0;
    frame.slot_1b8 = frame.slot_1dc;
    frame.slot_1c0 = frame.slot_1e4;
    FUN_00346a68(&frame.slot_1c0, &frame.slot_1c0, &frame.slot_1cc);
    object_ptr = (LocalView_p2r5_b11_00_002ef300_tmp2 *) 1;
    do
    {
      word = object_ptr != 0;
      object_ptr = ((void *) object_ptr) + (-1);
    }
    while (word);
    object_ptr = (LocalView_p2r5_b11_00_002ef300_tmp2 *) 1;
    do
    {
      word = object_ptr != 0;
      object_ptr = ((void *) object_ptr) + (-1);
    }
    while (word);
    FUN_0034c9ec(frame.slot_1e4, frame.slot_1e0, frame.slot_1dc, frame.slot_1c0, frame.slot_1bc, frame.slot_1b8, gt_fpu_from_bits(frame.slot_1d8), gt_fpu_from_bits(frame.slot_1d4), frame.slot_110, gt_fpu_from_bits(frame.slot_1d0));
    thunk_FUN_fix58f434_0034a994(frame.slot_d0, frame.slot_110, frame.slot_4c);
    frame.slot_90[1] = 3.4028235e+38f;
    frame.slot_90[3] = -3.4028235e+38f;
    frame.slot_90[0] = 3.4028235e+38f;
    frame.slot_90[2] = -3.4028235e+38f;
    if (value3 != 0)
    {
      object_ptr = 0;
      record_ptr = GT_LOAD_P(LocalView_p2r5_b11_00_002ef300_ptr2, frame.slot_50);
      do
      {
        frame.slot_1b0 = record_ptr->u32_4;
        frame.slot_1ac = record_ptr->u32_8;
        frame.slot_1b4 = record_ptr->u32_0;
        FUN_00346ce0(frame.slot_1a8, frame.slot_d0, &frame.slot_1b4);
        delta = 0;
        node_ptr = (void *) frame.slot_90;
        item_ptr = (void *) frame.slot_70;
        aux_ptr = frame.slot_1a8;
        do
        {
          delta = delta + 1;
          scale_f = GenDivF(*aux_ptr, GenNegF(frame.slot_1a8[2]));
          aux_ptr = (float *) (((u8 *) aux_ptr) + 4);
          if (scale_f < node_ptr->f32_0)
          {
            node_ptr->f32_0 = scale_f;
            *((float *) (((void *) item_ptr) + (-16))) = frame.slot_1a8[0];
            *((float *) (((void *) item_ptr) + (-12))) = frame.slot_1a8[1];
            *((float *) (((void *) item_ptr) + (-8))) = frame.slot_1a8[2];
          }
          if (node_ptr->f32_8 < scale_f)
          {
            node_ptr->f32_8 = scale_f;
            item_ptr->f32_8 = frame.slot_1a8[0];
            item_ptr->f32_c = frame.slot_1a8[1];
            item_ptr->f32_10 = frame.slot_1a8[2];
          }
          item_ptr = (LocalView_p2r5_b11_00_002ef300_ptr *) (((u8 *) item_ptr) + 0xc);
          node_ptr = (LocalView_p2r5_b11_00_002ef300_fval *) (((u8 *) node_ptr) + 4);
        }
        while (delta != 2);
        object_ptr = (LocalView_p2r5_b11_00_002ef300_tmp2 *) (((u8 *) object_ptr) + 1);
        record_ptr = (LocalView_p2r5_b11_00_002ef300_ptr2 *) (((u8 *) record_ptr) + 12);
      }
      while (value3 != object_ptr);
    }
    data_word = frame.slot_1cc;
    distance = (u32) (GenDivF(GenSubF(frame.slot_90[2], frame.slot_90[0]), GenMulF(GenSubF(value->f32_c, value->f32_4), rate_f)) <= GenDivF(GenSubF(frame.slot_90[3], frame.slot_90[1]), GenMulF(level_f, GenSubF(value->f32_10, value->f32_8))));
    object_ptr = (LocalView_p2r5_b11_00_002ef300_tmp2 *) (value_bytes + (distance * 4));
    delta_f = GenMulF(frame.slot_230[distance], object_ptr->f32_c);
    ratio_f = GenMulF(object_ptr->f32_4, frame.slot_230[distance]);
    time_f = ((float *) (void *) &frame)[(distance * 4) + 0x6c];
    offset = distance ^ 1;
    weight_f = GenDivF(GenAddF(frame.slot_68[distance * 4], GenSubF(GenSubF(GenMulF(ratio_f, GenNegF(((float *) (void *) &frame)[(distance * 3) + 0x6e])), GenMulF(delta_f, GenNegF(frame.slot_68[(distance * 3) + 2]))), time_f)), GenSubF(delta_f, ratio_f));
    object_ptr = (LocalView_p2r5_b11_00_002ef300_tmp2 *) (value_bytes + (offset * 4));
    scale_f = frame.slot_230[offset];
    factor_f = object_ptr->f32_c;
    value_f = object_ptr->f32_4;
    stride = stride + (-1);
    frame.slot_230[distance + 2] = GenDivF(GenAddF(GenSubF(GenSubF(GenMulF(GenNegF(((float *) (void *) &frame)[(distance * 3) + 0x6e]), GenMulF(ratio_f, delta_f)), GenMulF(GenNegF(frame.slot_68[(distance * 3) + 2]), GenMulF(ratio_f, delta_f))), GenMulF(delta_f, time_f)), GenMulF(ratio_f, frame.slot_68[distance * 4])), GenSubF(delta_f, ratio_f));
    ratio_f = GenSubF(weight_f, ((float *) (void *) &frame)[(offset * 3) + 0x6e]);
    delta_f = GenSubF(weight_f, frame.slot_68[(offset * 3) + 2]);
    frame.slot_230[offset + 2] = GenDivF(GenSubF(GenSubF(GenAddF(GenMulF(delta_f, GenMulF(GenMulF(value_f, scale_f), ratio_f)), GenMulF(delta_f, GenMulF(GenMulF(scale_f, factor_f), ratio_f))), GenMulF(((float *) (void *) &frame)[(offset * 4) + 0x6c], delta_f)), GenMulF(ratio_f, frame.slot_68[offset * 4])), GenAddF(ratio_f, delta_f));
    frame.slot_208 = data_word;
    frame.slot_204 = frame.slot_1c8;
    frame.slot_200 = frame.slot_1c4;
    FUN_c667_003465e8(weight_f, &frame.slot_208);
    frame.slot_210 = frame.slot_100;
    frame.slot_214 = frame.slot_110[0];
    frame.slot_20c = frame.slot_f0;
    FUN_003465e8(frame.slot_230[2], &frame.slot_214);
    frame.slot_1fc = frame.slot_208;
    frame.slot_1f8 = frame.slot_204;
    frame.slot_1f4 = frame.slot_200;
    FUN_6769_00346a68(&frame.slot_1fc, &frame.slot_1fc, &frame.slot_214);
    frame.slot_21c = frame.slot_fc;
    frame.slot_220 = frame.slot_110[1];
    frame.slot_218 = frame.slot_ec;
    FUN_003465e8(frame.slot_230[3], (float *) (((u8 *) frame.slot_230) + 16));
    frame.slot_1f0 = frame.slot_1fc;
    frame.slot_1ec = frame.slot_1f8;
    frame.slot_1e8 = frame.slot_1f4;
    FUN_6769_00346a68(&frame.slot_1f0, &frame.slot_1f0, (float *) (((u8 *) frame.slot_230) + 16));
    FUN_00346a34(&frame.slot_1e4, &frame.slot_1e4, &frame.slot_1f0);
  }
  while (stride != 0);
  frame.slot_1a8[0] = frame.slot_1e4;
  frame.slot_1a8[1] = (float) frame.slot_1e0;
  frame.slot_1a8[2] = (float) frame.slot_1dc;
  FUN_00346a68(frame.slot_1a8, frame.slot_1a8, &frame.slot_1cc);
  FUN_6e87_0034c9ec(frame.slot_1e4, frame.slot_1e0, frame.slot_1dc, frame.slot_1a8[0], frame.slot_1a8[1], frame.slot_1a8[2], gt_fpu_from_bits(frame.slot_1d8), gt_fpu_from_bits(frame.slot_1d4), (Arg0Object_bd68d8 *) (value_bytes + 0x60), gt_fpu_from_bits(frame.slot_1d0));
  return;
}
