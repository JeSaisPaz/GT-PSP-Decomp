/* GT PSP EBOOT 0x0014C77C - build the gear, spring and axle profile record. */
#include "r3_rows.h"

void leaf_0014c77c_init_gear_profile(R3CarSetup *setup, R3GearDyno *dyno,
                                     R3RateSourceB *limits)
{
  const float kZero = gt_fpu_from_bits(0u);
  const float kOne = gt_fpu_from_bits(0x3F800000u);
  const float kGravity = gt_fpu_from_bits(0x411CCCCDu);
  const float kHundredth = gt_fpu_from_bits(0x3C23D70Au);
  const float kTenth = gt_fpu_from_bits(0x3DCCCCCDu);
  const float kMilli = gt_fpu_from_bits(0x3A83126Fu);
  const float kFourThousand = gt_fpu_from_bits(0x457A0000u);
  const float kThreeThousandFiveHundred = gt_fpu_from_bits(0x455AC000u);
  const float kAngleStep = gt_fpu_from_bits(0x3DD67750u);
  const float kSixty = gt_fpu_from_bits(0x42700000u);
  const float kTwoPi = gt_fpu_from_bits(0x40C90FDBu);
  const float kRatio = gt_fpu_from_bits(0x4031C71Du);
  R3GearProfile *prefix = (R3GearProfile *) ((void *) dyno);
  R3BytePair pair;
  float ratios[2];
  u32 count;
  u32 kind;
  u32 count_before;
  u32 i;
  u32 k;
  u32 j;
  u8 mode;
  u8 flag04;
  u8 other;
  int done;
  float base;
  float scale;
  float value;
  float negated;
  float factor;
  float weight;
  float ratio;
  float spring;
  float inverse;
  u16 height;
  u16 start;
  (void) r3_fn_0014d5c4(setup, &dyno->kind_00, &dyno->flag_01, &dyno->driven_02, &dyno->mode_03, &dyno->factor_08, &dyno->weight_0C);
  dyno->byte_16 = setup->byte_12C;
  dyno->byte_17 = setup->byte_12D;
  leaf_001403bc_clamp_byte_pair(&dyno->byte_16, &dyno->byte_17);
  for (i = 0u; i < 2u; ++i)
  {
    u32 mapped = batch_0014c64c_find_signed_byte((u32) ((s32) setup->bytes_168[i]));
    dyno->bytes_14[i] = (u8) mapped;
  }

  batch_0014c714_set_two_bytes(dyno->kind_00, &pair);
  for (i = 0u; i < 2u; ++i)
  {
    u8 bit = (i == 0u) ? (pair.first_00) : (pair.second_01);
    if (bit == 0u)
    {
      if (dyno->bytes_14[i] != 0u)
        dyno->bytes_14[i] = 0u;
    }
    else
      if (dyno->bytes_14[i] == 0u)
    {
      dyno->bytes_14[i] = 2u;
    }
  }

  for (i = 0u; i < 2u; ++i)
  {
    float x;
    float y;
    float z;
    mode = dyno->bytes_14[i];
    if (mode >= 8u)
      continue;
    x = gt_fpu_cvt_s_w((s32) setup->bytes_16A[i]);
    y = gt_fpu_cvt_s_w((s32) setup->bytes_16C[i]);
    z = gt_fpu_cvt_s_w((s32) setup->bytes_16E[i]);
    switch (mode)
    {
      case 0u:

      case 1u:

      case 2u:
        dyno->values_1C[i] = kZero;
        dyno->values_24[i] = kZero;
        dyno->values_2C[i] = kZero;
        break;

      case 3u:

      case 4u:

      case 6u:
        dyno->values_1C[i] = gt_fpu_mul(x, kGravity);
        dyno->values_24[i] = gt_fpu_mul(y, kHundredth);
        dyno->values_2C[i] = gt_fpu_mul(z, kHundredth);
        break;

      case 5u:
        dyno->values_1C[i] = gt_fpu_mul(x, x);
        dyno->values_2C[i] = kZero;
        dyno->values_24[i] = gt_fpu_mul(gt_fpu_mul(y, kTenth), kGravity);
        break;

      default:
        dyno->values_1C[i] = gt_fpu_mul(x, kHundredth);
        dyno->values_24[i] = gt_fpu_mul(y, kHundredth);
        dyno->values_2C[i] = gt_fpu_mul(z, kHundredth);
        break;

    }

  }

  {
    u8 flag156 = setup->byte_156;
    u8 flag157 = setup->byte_157;
    u8 value155 = setup->byte_155;
    int rebuild;
    if (flag156 != 0u)
      rebuild = flag157 != 0u;
    else
      if (flag157 == 0u)
      rebuild = 0;
    else
      if (value155 < 3u)
      rebuild = 0;
    else
      rebuild = setup->levels_138[1] == 0;
    if (rebuild)
    {
      u32 argument = (flag157 == 0xFFu) ? (0xFFu) : (((u32) flag157) * 10u);
      for (i = 0u; i < 10u; ++i)
        setup->levels_138[i] = (s16) (-1);

      r3_fn_001454d4(setup, argument, setup->levels_138, 0u);
      value155 = setup->byte_155;
    }
    dyno->count_10 = value155;
  }
  dyno->mode_11 = setup->byte_158;
  if (setup->byte_158 == 5u)
    dyno->mode_11 = 2u;
  count = dyno->count_10;
  kind = dyno->mode_11;
  count_before = count;
  if (count_before >= 10u)
  {
    count = 9u;
    dyno->count_10 = 9u;
    kind = dyno->mode_11;
  }
  else
    if (count_before == 0u)
  {
    count = 1u;
    dyno->count_10 = 1u;
    kind = dyno->mode_11;
  }
  else
  {
    done = 0;
    if ((kind == 3u) && (count_before != 1u))
    {
      count = 1u;
      dyno->count_10 = 1u;
      done = 1;
    }
    if (((!done) && (setup->byte_158 == 1u)) && (count_before < 2u))
    {
      dyno->mode_11 = 0u;
      kind = 0u;
    }
  }
  dyno->byte_13 = 0u;
  if ((kind < 9u) && (((1u << (kind & 31u)) & 0x166u) != 0u))
    dyno->byte_13 = 1u;
  base = (setup->half_150 < 500) ? (kFourThousand) : (gt_fpu_cvt_s_w((s32) setup->half_150));
  scale = gt_fpu_mul(base, kMilli);
  for (k = 0u; k <= count; ++k)
  {
    s16 half = setup->levels_138[k];
    if (half < 100)
    {
      if (k >= 2u)
      {
        count = k - 1u;
        dyno->count_10 = (u8) count;
        break;
      }
      value = gt_fpu_mul((k == 1u) ? (kFourThousand) : (kThreeThousandFiveHundred), kMilli);
    }
    else
    {
      value = gt_fpu_mul(gt_fpu_cvt_s_w((s32) half), kMilli);
    }
    dyno->values_58[k] = gt_fpu_mul(scale, value);
  }

  negated = gt_fpu_neg(dyno->values_58[0]);
  dyno->values_58[0] = negated;
  mode = setup->byte_154;
  if (((mode != 0u) && (mode != 4u)) && (setup->half_152 >= 500))
  {
    factor = gt_fpu_mul(gt_fpu_cvt_s_w((s32) setup->half_152), kMilli);
    if (mode == 2u)
    {
      factor = gt_fpu_div(factor, scale);
      dyno->values_58[0] = gt_fpu_mul(negated, factor);
      for (k = 5u; k <= count; ++k)
        dyno->values_58[k] = gt_fpu_mul(factor, dyno->values_58[k]);

    }
    else
      if (mode == 3u)
    {
      factor = gt_fpu_div(factor, scale);
      dyno->values_58[0] = gt_fpu_mul(negated, factor);
      for (k = 3u; ((s32) k) < 5; ++k)
        dyno->values_58[k] = gt_fpu_mul(factor, dyno->values_58[k]);

    }
    else
      if (mode == 1u)
    {
      for (k = 0u; k <= count; ++k)
        dyno->values_58[k] = gt_fpu_mul(factor, dyno->values_58[k]);

    }
  }
  for (i = 0u; i < 2u; ++i)
  {
    (void) r3_fn_0014d4a4(setup, i, &dyno->values_A8[i], &dyno->values_B8[i], &dyno->values_C0[i]);
    if (dyno->values_A8[i] != kZero)
      dyno->values_B0[i] = gt_fpu_div(kOne, dyno->values_A8[i]);
  }

  dyno->flag_04 = 0u;
  if ((dyno->kind_00 == 5u) && (dyno->values_A8[0] != dyno->values_A8[1]))
    dyno->flag_04 = 1u;
  if (setup->byte_154 == 4u)
    dyno->flag_04 = 1u;
  for (i = 0u; i < 2u; ++i)
    ratios[i] = gt_fpu_mul(gt_fpu_cvt_s_w((s32) setup->half_174[i]), kHundredth);

  for (i = 0u; i < 2u; ++i)
  {
    ratio = ratios[i];
    if (ratio != kZero)
    {
      spring = dyno->values_A8[i];
      inverse = dyno->values_B0[i];
      dyno->values_D0[i] = gt_fpu_div(spring, ratio);
      dyno->values_E8[i] = gt_fpu_mul(inverse, gt_fpu_mul(ratio, inverse));
    }
  }

  value = gt_fpu_mul(gt_fpu_cvt_s_w((s32) setup->value_B8), kMilli);
  dyno->value_18 = value;
  if (setup->value_B8 != 0u)
    dyno->value_E4 = gt_fpu_div(kOne, value);
  flag04 = dyno->flag_04;
  other = dyno->driven_02;
  for (i = 0u; i < 2u; ++i)
  {
    s16 half = (i == 0u) ? (setup->half_164) : (setup->half_166);
    weight = gt_fpu_mul(gt_fpu_cvt_s_w((s32) half), kHundredth);
    if ((flag04 != 0u) && (other != ((u8) i)))
      weight = gt_fpu_mul(weight, gt_fpu_div(dyno->values_A8[other], dyno->values_A8[i]));
    ratio = ratios[i];
    dyno->values_D8[i] = gt_fpu_add(gt_fpu_mul(weight, scale), gt_fpu_add(ratio, ratio));
  }

  dyno->value_E0 = gt_fpu_div(kOne, gt_fpu_add(dyno->values_D8[0], dyno->values_D8[1]));
  count = dyno->count_10;
  dyno->half_34 = (u16) (((u32) setup->byte_160) * 10u);
  dyno->limit_36 = (u16) (((u32) setup->byte_BE) * 100u);
  for (k = 0u; k <= count; ++k)
  {
    float divisor = dyno->values_A8[dyno->driven_02];
    dyno->values_80[k] = gt_fpu_div(dyno->values_58[k], divisor);
  }

  if (batch_0014c770_byte13_nonzero(prefix) != 0u)
  {
    dyno->half_34 = limits->value_CE;
  }
  else
  {
    s32 lowest = ((s32) dyno->half_34) - 100;
    s32 limit = (s32) limits->value_CE;
    if (lowest < limit)
      dyno->half_34 = (u16) (limit + 100);
  }
  if (count > 1u)
  {
    float height_scaled;
    height = dyno->limit_36;
    start = dyno->half_34;
    height_scaled = gt_fpu_mul(gt_fpu_cvt_s_w((s32) height), kAngleStep);
    for (j = 0u; (j + 2u) <= count; ++j)
    {
      float numerator;
      float drop;
      s32 target;
      s32 drop_trunc;
      s32 low;
      dyno->halfwords_38[j] = height;
      numerator = gt_fpu_mul(height_scaled, dyno->values_58[2u + j]);
      numerator = gt_fpu_div(numerator, dyno->values_58[1u + j]);
      numerator = gt_fpu_mul(numerator, kSixty);
      numerator = gt_fpu_div(numerator, kTwoPi);
      target = gt_fpu_trunc_w(numerator);
      if ((r3_rows_data_004da666 != 0u) && (j == 0u))
        target = (target + ((s32) start)) / 2;
      drop = gt_fpu_mul(dyno->values_80[2u + j], kRatio);
      drop = gt_fpu_mul(drop, kSixty);
      drop = gt_fpu_div(drop, kTwoPi);
      drop_trunc = gt_fpu_trunc_w(drop);
      low = target - drop_trunc;
      if (low < (((s32) start) + 500))
        low = ((s32) start) + 500;
      dyno->halfwords_48[j] = (u16) low;
    }

  }
  if (leaf_00157bc4_is_byte11_one_or_two(prefix) != 0u)
  {
    count = dyno->count_10;
    if (count >= 2u)
    {
      for (j = 0u; (j + 2u) <= count; ++j)
        dyno->values_58[2u + j] = gt_fpu_div(dyno->values_58[2u + j], dyno->values_58[1u]);

    }
  }
  (void) leaf_0013ab08_gear_band_from_rpm(prefix);
  if (setup->byte_01 == 5u)
    dyno->kind_12 = 4u;
}

