/* GT PSP EBOOT 0x0013D6B8 - 100 divided by the byte value as signed float. */
#include "r3_batch.h"

float batch_0013d6b8_speed_from_byte(u32 value)
{
  value &= 0xFFu;
  return gt_fpu_div(100.0f, gt_fpu_cvt_s_w((s32) value));
}


