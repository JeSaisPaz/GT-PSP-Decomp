/* GT PSP EBOOT 0x0017e3f8 - leaf helper */
#include "p2r2_b05_00.h"
#include "../include/gt_fpu.h"
void *gen_p2r2_b05_00_0017e3f8(float value_float, float value2_float, float fvalue3, Arg3Object_e699ec *value4, u32 value5)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u8 *value4_bytes = (u8 *) value4;
  u8 *gen_ptr_004f28e8_bytes = (u8 *) GT_LOAD_P(void, gen_ptr_004f28e8);
  Frame_0017e3f8 frame;
  s32 state;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  switch (((s8) value4->u8_206))
  {
    case 0:
      FUN_0017fe84(((void *) value4) + 0xf0);
      scale_f = GenMulF(*((float *) (gen_ptr_004f28e8_bytes + 0x20)), 14.0f);
      value4->f32_234 = scale_f;
      if (scale_f <= 0.0f)
    {
      value4->f32_234 = GenBitsF32((u32) 0x41000000);
    }
      FUN_0017b134(frame.slot_3c, value4);
      ratio_f = FUN_00249a48(GT_LOAD_P(void, gen_ptr_004f28e8), GT_LOAD_P(u8, frame.slot_3c[0]));
      value4->f32_208 = ratio_f;
      FUN_0016635c(value4, 0, 0, &value4->f32_20c, &value4->f32_210);
      scale_f = value4->f32_20c;
      if (value4->f32_208 <= GenMulF(scale_f, 0.9f))
    {
      value4->u8_204 = 1;
      ratio_f = GenBitsF32((u32) 0);
      value4->f32_214 = GenMulF(GenSubF(scale_f, value4->f32_208), 0.5f);
      if (value4->s32_1ec != 5)
      {
        ratio_f = value4->f32_210;
      }
      value_f = value4->f32_214;
      value4->f32_218 = ratio_f;
    }
    else
    {
      value4->u8_204 = 0;
      ratio_f = GenBitsF32((u32) 0);
      value4->f32_214 = GenMulF(scale_f, 0.05f);
      if (value4->s32_1ec != 5)
      {
        ratio_f = value4->f32_210;
      }
      value_f = value4->f32_214;
      value4->f32_218 = ratio_f;
    }
      value4->f32_224 = value_f;
      value4->u32_220 = 0;
      value4->u32_21c = 0;
      value4->f32_230 = value4->f32_218;
      value4->u32_22c = 0;
      value4->u32_228 = 0;
      value4->f32_23c = GenBitsF32((u32) value);
      value4->s8_206 = value4->s8_206 + '\x01';
      if ((GT_LOAD_P(u8, frame.slot_3c[0]) + (-0xc)) == gen_arru8_00570fd0)
      goto label_1;
      state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c[0]) + (-4), 0xffffffff);
      if (state < 1)
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c[0]) + (-0xc), frame.slot_3f);
      scale_f = value4->f32_23c;
    }
    else
    {
      scale_f = value4->f32_23c;
    }
      goto label_2;

    case 1:
      label_1:
    scale_f = value4->f32_23c;

      label_2:
    weight_f = (float) FUN_001a4e8c(value5);

      value4->f32_23c = GenSubF(scale_f, weight_f);
      if (GenSubF(scale_f, weight_f) < 0.0f)
    {
      value4->u8_205 = 1;
      value4->s8_206 = value4->s8_206 + '\x01';
    }
      break;

    case 2:
      scale_f = value4->f32_218;
      if (0.0f < scale_f)
    {
      weight_f = (float) FUN_001a4e8c(value5);
      scale_f = GenSubF(scale_f, GenMulF(fvalue3, weight_f));
      value4->f32_218 = scale_f;
    }
      if (scale_f <= 0.0f)
    {
      value4->f32_218 = GenBitsF32((u32) 0);
      if ((value4->s8_204 == '\0') || (value4->s32_1ec == 4))
      {
        value4->f32_23c = GenBitsF32((u32) 0x3f800000);
        value4->s8_206 = value4->s8_206 + '\x01';
      }
      else
      {
        value4->u8_206 = 100;
      }
    }
      break;

    case 3:
      weight_f = value4->f32_23c;
      scale_f = (float) FUN_001a4e8c(value5);
      weight_f = GenSubF(weight_f, scale_f);
      value4->f32_23c = weight_f;
      if (weight_f < 0.0f)
    {
      if (value4->s32_1ec == 2)
      {
        value4->u8_206 = 4;
      }
      else
        if (value4->s32_1ec == 100)
      {
        value4->u8_206 = 100;
      }
      else
      {
        value4->u8_206 = 10;
      }
    }
      break;

    case 4:
      factor_f = value4->f32_234;
      delta_f = value4->f32_238;
      weight_f = value4->f32_214;
      scale_f = (float) FUN_001a4e8c(value5);
      weight_f = GenSubF(weight_f, GenMulF(GenMulF(factor_f, delta_f), scale_f));
      value4->f32_214 = weight_f;
      if (weight_f < GenNegF(GenSubF(value4->f32_208, value4->f32_20c)))
    {
      value4->s8_206 = value4->s8_206 + '\x01';
      value4->f32_23c = GenDivF(GenDivF(GenMulF(value4->f32_20c, 0.75f), value4->f32_234), value4->f32_238);
    }
      break;

    case 5:
      weight_f = value4->f32_23c;
      scale_f = (float) FUN_001a4e8c(value5);
      weight_f = GenSubF(weight_f, scale_f);
      value4->f32_23c = weight_f;
      if (weight_f < 0.0f)
    {
      value4->s8_206 = value4->s8_206 + '\x01';
    }
      break;

    case 6:
      weight_f = value4->f32_218;
      scale_f = value4->f32_210;
      if (weight_f < scale_f)
    {
      factor_f = (float) FUN_001a4e8c(value5);
      scale_f = value4->f32_210;
      weight_f = GenAddF(weight_f, GenMulF(factor_f, fvalue3));
      value4->f32_218 = weight_f;
    }
      if (scale_f <= weight_f)
    {
      value4->f32_218 = scale_f;
      scale_f = GenMulF(value4->f32_20c, 0.05f);
      value4->u32_21c = 0;
      value4->f32_214 = scale_f;
      value4->f32_224 = scale_f;
      value4->u32_220 = 0;
      value4->u32_228 = 0;
      value4->f32_230 = value4->f32_218;
      value4->u32_22c = 0;
      value4->f32_23c = GenBitsF32((u32) value2);
      value4->u8_206 = 1;
    }
      break;

    case 7:

    case 8:

    case 9:

    case 0xd:

    case 0xe:

    case 0xf:

    case 0x10:

    case 0x11:

    case 0x12:

    case 0x13:
      break;

    case 10:
      factor_f = value4->f32_234;
      delta_f = value4->f32_238;
      weight_f = value4->f32_214;
      scale_f = (float) FUN_001a4e8c(value5);
      weight_f = GenSubF(weight_f, GenMulF(GenMulF(factor_f, delta_f), scale_f));
      value4->f32_214 = weight_f;
      if (weight_f < GenNegF(GenAddF(GenSubF(value4->f32_208, value4->f32_20c), 20.0f)))
    {
      value4->s8_206 = value4->s8_206 + '\x01';
      FUN_0017e268(value4, value5);
      ratio_f = value4->f32_214;
      goto label_3;
    }
      break;

    case 0xb:
      factor_f = value4->f32_234;
      delta_f = value4->f32_238;
      weight_f = value4->f32_214;
      scale_f = (float) FUN_001a4e8c(value5);
      weight_f = GenSubF(weight_f, GenMulF(GenMulF(factor_f, delta_f), scale_f));
      value4->f32_214 = weight_f;
      if (weight_f < GenNegF(GenAddF(value4->f32_208, 20.0f)))
    {
      value4->f32_23c = GenBitsF32((u32) value2);
      value4->s8_206 = value4->s8_206 + '\x01';
    }
      break;

    case 0xc:
      weight_f = value4->f32_23c;
      scale_f = (float) FUN_001a4e8c(value5);
      weight_f = GenSubF(weight_f, scale_f);
      value4->f32_23c = weight_f;
      if (weight_f < 0.0f)
    {
      if (value4->s8_204 == '\0')
      {
        scale_f = GenMulF(value4->f32_20c, 0.05f);
        value4->f32_218 = value4->f32_210;
        value4->f32_214 = scale_f;
        value4->f32_224 = scale_f;
        value4->u32_220 = 0;
        value4->u32_21c = 0;
        value4->u32_22c = 0;
        value4->f32_230 = value4->f32_218;
        value4->u32_228 = 0;
        value4->f32_23c = GenBitsF32((u32) value2);
      }
      else
      {
        value4->u32_21c = 0;
        value4->f32_218 = value4->f32_210;
        scale_f = GenMulF(GenSubF(value4->f32_20c, value4->f32_208), 0.5f);
        value4->u32_228 = 0;
        value4->f32_214 = scale_f;
        value4->f32_224 = scale_f;
        value4->u32_220 = 0;
        value4->u32_22c = 0;
        value4->f32_230 = value4->f32_218;
      }
      if (value4->s8_1fc == '\0')
      {
        if ((value4->s32_1ec == 3) || (value4->s32_1ec == 5))
        {
          value4->u8_206 = 0x14;
        }
        else
        {
          value4->u8_206 = 1;
        }
      }
      else
      {
        value4->u8_206 = 100;
      }
      FUN_0017e330(value4, value5);
      ratio_f = value4->f32_214;
      goto label_3;
    }
      break;

    case 0x14:
      FUN_0017fe84(((void *) value4) + 0xf0);
      scale_f = GenMulF(*((float *) (gen_ptr_004f28e8_bytes + 0x20)), 14.0f);
      value4->f32_234 = scale_f;
      if (scale_f <= 0.0f)
    {
      value4->f32_234 = GenBitsF32((u32) 0x41000000);
    }
      FUN_0017b134(frame.slot_3c, value4);
      ratio_f = FUN_00249a48(GT_LOAD_P(void, gen_ptr_004f28e8), GT_LOAD_P(u8, frame.slot_3c[0]));
      value4->f32_208 = ratio_f;
      FUN_0016635c(value4, 0, 0, &value4->f32_20c, &value4->f32_210);
      value4->f32_218 = GenBitsF32((u32) 0);
      scale_f = GenAddF(value4->f32_20c, 20.0f);
      value4->u8_204 = 0;
      value4->f32_214 = scale_f;
      value4->f32_224 = scale_f;
      value4->u32_220 = 0;
      value4->u32_22c = 0;
      value4->f32_230 = value4->f32_218;
      value4->u8_206 = 10;
      value4->u32_21c = 0;
      value4->f32_23c = GenBitsF32((u32) 0);
      value4->u8_205 = 1;
      value4->u32_228 = 0;
      if ((GT_LOAD_P(u8, frame.slot_3c[0]) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c[0]) + (-4), 0xffffffff);
      if (state < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c[0]) + (-0xc), &frame.slot_40);
        ratio_f = value4->f32_214;
      }
      else
      {
        ratio_f = value4->f32_214;
      }
      goto label_3;
    }

  }

  ratio_f = value4->f32_214;
  label_3:
  FUN_00325034(ratio_f, 0.10000000149011612f, (Arg3Object_e699ec *) (value4_bytes + 0x21c));

  return gt_ptr_from_u32(FUN_c500_00325034(value4->f32_218, 0.30000001192092896f, (Arg3Object_e699ec *) (value4_bytes + 0x228)));
}
