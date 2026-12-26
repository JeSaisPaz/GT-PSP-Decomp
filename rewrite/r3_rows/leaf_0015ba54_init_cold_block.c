/* GT PSP EBOOT 0x0015BA54 - initialize the cold-start block from the ramp tables. */
#include "r3_rows.h"

u32 leaf_0015ba54_init_cold_block(R3ColdBlock *block, u32 value)
{
  const float kPerRow = r3_bits_f32(0x3E8E38E4u);
  const float kThousandth = r3_bits_f32(0x3A83126Fu);
  const float kHundredth = r3_bits_f32(0x3C23D70Au);
  const float kFiveThousandths = r3_bits_f32(0x3BA3D70Au);
  const float kTenth = r3_bits_f32(0x3DCCCCCDu);
  const float kTwoPi = r3_bits_f32(0x40C90FDBu);
  const float kHundred = r3_bits_f32(0x42C80000u);
  const float kTen = r3_bits_f32(0x41200000u);
  const float kOne = r3_bits_f32(0x3F800000u);
  const R3RampTable *table = &r3_rows_table_004da508;
  u32 selector = (value == 0xFFFFFFFFu) ? (0u) : (value);
  u32 rows = table->rows_23;
  u32 i;
  u32 row;
  u32 byte;
  u8 last = 0;
  for (i = 0u; i < rows; ++i)
  {
    block->first_curve_0C[i] = gt_fpu_mul((float) (((s32) table->speed_low_24[i]) << 1), kPerRow);
    block->second_curve_2C[i] = gt_fpu_mul((float) table->speed_high_2C[i], kThousandth);
  }

  r3_fn_00142734(block, rows, block->first_curve_0C, block->second_curve_2C, 0u, 0u);
  if (table->hundredths_34 != 0u)
  {
    float quotient = gt_fpu_div((float) table->hundredths_34, kHundred);
    block->factor_4C = gt_fpu_add(quotient, kOne);
  }
  else
  {
    block->factor_4C = kOne;
  }
  for (i = 0u; i < 2u; ++i)
  {
    block->pair_a_50[i] = gt_fpu_mul((float) table->pair_a_0C[i], kFiveThousandths);
    block->pair_b_58[i] = gt_fpu_mul((float) table->pair_b_12[i], kFiveThousandths);
    block->pair_c_60[i] = gt_fpu_mul((float) table->pair_c_18[i], kFiveThousandths);
  }

  block->singles_68[0] = gt_fpu_mul((float) table->single_11, kFiveThousandths);
  block->singles_68[1] = gt_fpu_mul((float) table->single_17, kFiveThousandths);
  block->singles_68[2] = gt_fpu_mul((float) table->single_1D, kFiveThousandths);
  if (table->tenths_1E != 0u)
    block->tenth_134 = gt_fpu_div((float) table->tenths_1E, kTen);
  else
    block->tenth_134 = kOne;
  if (table->percent_1F != 0u)
    block->percent_138 = gt_fpu_div((float) (100 - ((s32) table->percent_1F)), kHundred);
  else
    block->percent_138 = 0.0f;
  for (i = 0u; i < 2u; ++i)
  {
    byte = table->reciprocal_20[i];
    if (byte != 0u)
      block->reciprocal_13C[i] = gt_fpu_div(kOne, (float) (byte * 10u));
    else
      block->reciprocal_13C[i] = 0.0f;
  }

  if (table->permille_22 != 0u)
    block->permille_144 = gt_fpu_div((float) table->permille_22, kHundred);
  else
    block->permille_144 = kOne;
  for (i = 0u; i < 24u; ++i)
  {
    float product;
    row = ((selector == 3u) && (i == 5u)) ? (0xFu) : (i);
    byte = table->pair_low_38[i];
    if (byte != 0u)
      block->curve_74[i] = gt_fpu_div((float) byte, kHundred);
    else
      block->curve_74[i] = kOne;
    byte = table->pair_high_50[i];
    if (byte != 0u)
      block->recip_D4[i] = gt_fpu_div(kOne, (float) (byte * 10u));
    else
      block->recip_D4[i] = 0.0f;
    block->curve_148[i] = gt_fpu_mul(gt_fpu_cvt_s_w((s32) table->half_80[row]), kHundredth);
    block->scale_1A8[i] = gt_fpu_mul((float) table->gate_68[row], kThousandth);
    product = gt_fpu_mul((float) table->speed_B0[row], kTenth);
    block->omega_208[i] = gt_fpu_div(kTwoPi, product);
    last = table->flag_C8[row];
    block->flag_268[i] = last;
    block->flag_280[i] = table->flag_E0[row];
  }

  return (u8) (last);
}

