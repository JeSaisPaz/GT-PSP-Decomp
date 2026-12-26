/* GT PSP EBOOT 0x00150F2C - derive the heat constants at 0x08CF3430 from settings bytes F8..FB. */
#include "r3_batch.h"

void leaf_00150f2c_init_heat_table(void)
{
  const u8 *table = r3_hot_data_004da508;
  R3HeatConstTable *dest = &r3_hot_data_004ef430;
  const float one = 1.0f;
  volatile u32 thousandth_bits = 0x3DCCCCCDu;
  const float thousandth = r3b_bitsf(thousandth_bits);
  const float hundred = r3b_bitsf(0x42C80000u);
  float first = one;
  float second = one;
  u32 b_f8 = (u32) table[0xF8];
  u32 b_f9;
  float scaled;
  u32 b_fa;
  u32 b_fb;
  if (b_f8 != 0u)
    first = (float) b_f8;
  dest->value_00 = gt_fpu_div(one, r3_mul(first, r3b_bitsf(0x46192000u)));
  b_f9 = (u32) table[0xF9];
  if (b_f9 != 0u)
    second = (float) b_f9;
  scaled = r3_mul(r3_mul(second, thousandth), hundred);
  b_fb = (u32) table[0xFB];
  b_fa = (u32) table[0xFA];
  dest->value_08 = r3_mul((float) b_fa, r3b_bitsf(0x3E8E38E4u));
  dest->value_04 = gt_fpu_div(one, scaled);
  dest->value_0C = r3_mul((float) b_fb, r3b_bitsf(0x3C23D70Au));
}

