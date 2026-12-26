/* GT PSP EBOOT 0x001415E0 - seed the timing globals from the two tuning bytes. */
#include "r3_batch.h"

void batch_001415e0_init_timing_globals(void)
{
  const u8 *data = r3b_data_004da696;
  u32 second = data[0];
  float scale = gt_fpu_cvt_s_w((s32) data[1]);
  float result;
  r3b_global_004eeea0 = second;
  result = gt_fpu_add(gt_fpu_mul(scale, r3b_bitsf(0x3C23D70Au)), 1.0f);
  r3b_global_004eee9c = result;
}


