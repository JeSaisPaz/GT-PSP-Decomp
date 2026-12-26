/* GT PSP EBOOT 0x0014A678 - rebuild the colour table globals from EBOOT bytes. */
#include "r3_batch.h"

void batch_0014a678_update_color_table(void)
{
  const R3ColorTableSource *source = r3b_data_004da508;
  u32 selected = source->selected_139;
  u32 i;
  r3b_global_004eef0c[0] = selected;
  r3b_global_004eef0c[1] = source->secondary_13A;
  for (i = 0u; i < 2u; ++i)
  {
    const u8 *entry = (&source->red0_13B) + i;
    u8 red = entry[0];
    u8 green = entry[2];
    u8 blue = entry[4];
    if (red == 0u)
      selected = 0u;
    if (i == 0u)
    {
      r3b_global_004eef14.red0 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) red), r3b_bitsf(0x3AE4C388u));
      r3b_global_004eef14.blue0 = gt_fpu_cvt_s_w((s32) blue);
      r3b_global_004eef14.green0 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) green), 10.0f);
    }
    else
    {
      r3b_global_004eef14.red1 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) red), r3b_bitsf(0x3AE4C388u));
      r3b_global_004eef14.blue1 = gt_fpu_cvt_s_w((s32) blue);
      r3b_global_004eef14.green1 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) green), 10.0f);
    }
  }

  r3b_global_004eef0c[0] = selected;
}


