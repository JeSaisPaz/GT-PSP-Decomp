/* GT PSP EBOOT 0x000639d4 - leaf helper */
#include "p2r9s_b01_00.h"
#include "../include/gt_fpu.h"
void p2r9s_p2r9s_b01_00_000639d4(float fvalue, float fvalue2, float fvalue3, s32 value4, Arg4Object_c76783 *object5, s8 *object6)
{
  Frame_000639d4 frame;
  s8 word;
  LocalView_p2r9s_b01_00_000639d4_fval *object_ptr;
  u32 state;
  s8 *aux_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  factor_f = 0.0f;
  if (0.0f < fvalue2)
  {
    frame.slot_90 = object5->f32_0;
    frame.slot_8c = GenAddF(object5->f32_4, 1.5f);
    frame.slot_88 = object5->f32_8;
    delta_f = 1.0f;
    frame.slot_84 = 1.0f;
    FUN_00346774(frame.slot_80, value4 + 0x4390, &frame.slot_90);
    FUN_00346774(&frame.slot_90, value4 + 0x4290, frame.slot_80);
    ratio_f = frame.slot_8c;
    value_f = frame.slot_90;
    if (factor_f <= frame.slot_88)
    {
      weight_f = frame.slot_84;
      FUN_002f7ef4();
      FUN_00350fb8(0x6f);
      FUN_00350fb8(0x70);
      FUN_00350fb8(0x6c);
      FUN_00350fb8(0x6a);
      FUN_00354874(0x8002);
      FUN_003544b4(0x400);
      FUN_00354ad0(1, 1, 1, 1);
      object_ptr = GT_LOAD_P(void, gen_ptr_004f28e8);
      scale_f = 272.0f;
      ((float *) GT_LOAD_P(void, gen_ptr_004f28e8))[1] = factor_f;
      ratio_f = GenDivF(ratio_f, weight_f);
      object_ptr->f32_0 = factor_f;
      object_ptr = GT_LOAD_P(void, gen_ptr_004f28e8);
      ((float *) GT_LOAD_P(void, gen_ptr_004f28e8))[3] = 272.0f;
      object_ptr->f32_8 = 480.0f;
      object_ptr = GT_LOAD_P(void, gen_ptr_004f28e8);
      ((float *) GT_LOAD_P(void, gen_ptr_004f28e8))[8] = fvalue3;
      object_ptr->f32_24 = fvalue3;
      FUN_00248e38(GT_LOAD_P(void, gen_ptr_004f28e8), GenBitsF32(0x3f4ccccd), GenBitsF32(0x3f53d3d4), GenBitsF32(0x3f6feff0), fvalue2);
      FUN_00248e60(factor_f, factor_f, factor_f, factor_f, GT_LOAD_P(void, gen_ptr_004f28e8));
      ((float *) GT_LOAD_P(void, gen_ptr_004f28e8))[0x17] = factor_f;
      FUN_00248eb4(factor_f, factor_f, factor_f, fvalue2, GT_LOAD_P(void, gen_ptr_004f28e8));
      ((float *) GT_LOAD_P(void, gen_ptr_004f28e8))[0x18] = delta_f;
      object_ptr = GT_LOAD_P(void, gen_ptr_004f28e8);
      ratio_f = (float) (gt_fpu_trunc_w(GenMulF(GenSubF(0.5f, GenMulF(ratio_f, 0.5f)), scale_f)) - gt_fpu_trunc_w(fvalue));
      ((float *) GT_LOAD_P(void, gen_ptr_004f28e8))[0x13] = ratio_f;
      object_ptr->f32_54 = GenAddF(ratio_f, 50.0f);
      value_f = GenSubF(gt_fpu_cvt_s_w((s32) GenMulF(GenAddF(GenMulF(GenDivF(value_f, weight_f), 0.5f), 0.5f), 480.0f)), 200.0f);
      object_ptr->f32_48 = value_f;
      object_ptr->f32_50 = GenAddF(value_f, 400.0f);
      object_ptr = GT_LOAD_P(void, gen_ptr_004f28e8);
      *(((u8 *) GT_LOAD_P(void, gen_ptr_004f28e8)) + 0x16) = 9;
      object_ptr->f32_58 = gt_fpu_from_bits(gt_fpu_bits(object_ptr->f32_58) | 0x100);
      aux_ptr = (void *) frame.slot_80;
      while (1)
      {
        word = *object6;
        state = ((s32) word) & 0xc0;
        if (state == 0x40)
        {
          factor_f = GenAddF(factor_f, 0.7f);
        }
        else
          if (state == 0xc0)
        {
          factor_f = GenAddF(factor_f, delta_f);
        }
        else
          if (state == 0)
        {
          factor_f = GenAddF(factor_f, 0.7f);
        }
        object6 = (void *) (((u8 *) object6) + 1);
        if (10.7f < factor_f)
          break;
        *aux_ptr = word;
        aux_ptr = (void *) (((u8 *) aux_ptr) + 1);
      }

      __builtin_strncpy((char *) aux_ptr, "…", 4);
      FUN_00249b50(GT_LOAD_P(void, gen_ptr_004f28e8), frame.slot_80);
    }
  }
  return;
}
