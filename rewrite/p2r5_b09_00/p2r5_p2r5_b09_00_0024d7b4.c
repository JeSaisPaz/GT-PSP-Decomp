/* GT PSP EBOOT 0x0024d7b4 - leaf helper */
#include "p2r5_b09_00.h"
#include "../include/gt_fpu.h"
Arg0Object_ead1d7 *p2r5_p2r5_b09_00_0024d7b4(Arg0Object_ead1d7 *object, void *value2, s32 value3)
{
  s32 state;
  u32 result;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  u32 call_result;
  u64 out_value;
  value3 = value3 * 0x18;
  if (gen_arru8_0048a913[value3] == '-')
  {
    weight_f = GenNegF(*((float *) ((((((u32) ((u8) gen_arru8_0048a914[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a915[value3]))) * 4) + value2)));
  }
  else
  {
    weight_f = *((float *) ((((((u32) ((u8) gen_arru8_0048a914[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a915[value3]))) * 4) + value2));
  }
  if (weight_f < (-1.0f))
  {
    weight_f = -1.0f;
    label_1:
    out_value = FUN_0036cf28(weight_f);

  }
  else
  {
    out_value = 0x3ff0000000000000;
    if (weight_f < 1.0f)
      goto label_1;
  }
  out_value = FUN_003626e8((s32) out_value, (s32) (((u64) out_value) >> 0x20));
  value_f = GenBitsF32((u32) gt_fpu_bits(FUN_0036dec8((s32) out_value, (s32) (((u64) out_value) >> 0x20))));
  weight_f = (float) FUN_003622c4(value_f);
  if ((-1.0f) <= weight_f)
  {
    if (1.0f <= weight_f)
    {
      weight_f = 1.0f;
    }
  }
  else
  {
    weight_f = -1.0f;
  }
  if (GenAbsF(weight_f) <= 1e-06f)
  {
    if (gen_arru8_0048a922[value3] == '-')
    {
      weight_f = GenNegF(*((float *) ((((((u32) ((u8) gen_arru8_0048a923[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a924[value3]))) * 4) + value2)));
    }
    else
    {
      weight_f = *((float *) ((((((u32) ((u8) gen_arru8_0048a923[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a924[value3]))) * 4) + value2));
    }
    if (gen_arru8_0048a925[value3] == '-')
    {
      factor_f = GenNegF(*((float *) ((((((u32) ((u8) gen_arru8_0048a926[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a927[value3]))) * 4) + value2)));
    }
    else
    {
      factor_f = *((float *) ((((((u32) ((u8) gen_arru8_0048a926[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a927[value3]))) * 4) + value2));
    }
    call_result = 0;
    ratio_f = FUN_b592_00362fbc(weight_f, factor_f);
    goto label_2;
  }
  weight_f = GenDivF(1.0f, weight_f);
  if (gen_arru8_0048a916[value3] == '-')
  {
    factor_f = GenNegF(*((float *) ((((((u32) ((u8) gen_arru8_0048a917[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a918[value3]))) * 4) + value2)));
  }
  else
  {
    factor_f = *((float *) ((((((u32) ((u8) gen_arru8_0048a917[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a918[value3]))) * 4) + value2));
  }
  if (gen_arru8_0048a919[value3] == '-')
  {
    scale_f = GenNegF(*((float *) ((((((u32) ((u8) gen_arru8_0048a91a[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a91b[value3]))) * 4) + value2)));
  }
  else
  {
    scale_f = *((float *) ((((((u32) ((u8) gen_arru8_0048a91a[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a91b[value3]))) * 4) + value2));
  }
  ratio_f = FUN_b592_00362fbc(GenMulF(factor_f, weight_f), GenMulF(scale_f, weight_f));
  if (gen_arru8_0048a91c[value3] == '-')
  {
    factor_f = GenNegF(*((float *) ((((((u32) ((u8) gen_arru8_0048a91d[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a91e[value3]))) * 4) + value2)));
  }
  else
  {
    factor_f = *((float *) ((((((u32) ((u8) gen_arru8_0048a91d[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a91e[value3]))) * 4) + value2));
  }
  factor_f = GenMulF(factor_f, weight_f);
  if (gen_arru8_0048a91f[value3] == '-')
  {
    scale_f = GenNegF(*((float *) ((((((u32) ((u8) gen_arru8_0048a920[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a921[value3]))) * 4) + value2)));
  }
  else
  {
    scale_f = *((float *) ((((((u32) ((u8) gen_arru8_0048a920[value3])) * 4) + ((u32) ((u8) gen_arru8_0048a921[value3]))) * 4) + value2));
  }
  scale_f = GenMulF(scale_f, weight_f);
  if (factor_f < (-1.0f))
  {
    factor_f = -1.0f;
    label_3:
    out_value = FUN_0036cf28(factor_f);

  }
  else
  {
    out_value = 0x3ff0000000000000;
    if (factor_f < 1.0f)
      goto label_3;
  }
  out_value = FUN_003626e8((s32) out_value, (s32) (((u64) out_value) >> 0x20));
  call_result = gt_fpu_bits(FUN_0036dec8((s32) out_value, (s32) (((u64) out_value) >> 0x20)));
  if (scale_f < 0.0f)
  {
    out_value = FUN_e041_0036cf28(GenBitsF32(call_result));
    out_value = FUN_0036d2b0(0x54442d18, 0x400921fb, (s32) out_value, (s32) (((u64) out_value) >> 0x20));
    call_result = gt_fpu_bits(FUN_0036dec8((s32) out_value, (s32) (((u64) out_value) >> 0x20)));
  }
  out_value = FUN_e041_0036cf28(GenBitsF32(call_result));
  result = (u32) (((u64) out_value) >> 0x20);
  state = FUN_0036da90((s32) out_value, result, 0x54442d18, 0x400921fb);
  if (0 < state)
  {
    out_value = FUN_0036d2b0((s32) out_value, result, 0x54442d18, 0x401921fb);
    call_result = gt_fpu_bits(FUN_0036dec8((s32) out_value, (s32) (((u64) out_value) >> 0x20)));
  }
  label_2:
  object->f32_c = GenBitsF32((u32) 0x3f800000);

  object->u32_0 = 0;
  object->u32_4 = 0;
  object->u32_8 = 0;
  ((u32 *) object)[(u8) gen_arru8_0048a910[value3]] = call_result;
  ((u32 *) object)[(u8) gen_arru8_0048a911[value3]] = gt_fpu_bits(value_f);
  ((u32 *) object)[(u8) gen_arru8_0048a912[value3]] = gt_fpu_bits(ratio_f);
  return object;
}
