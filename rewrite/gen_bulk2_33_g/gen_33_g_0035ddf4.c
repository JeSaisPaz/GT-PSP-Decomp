/* GT PSP EBOOT 0x0035ddf4 - leaf helper */
#include "gen_bulk2_33_g.h"
extern u8 gen_data_0056a1a0[];

void gen_33_g_0035ddf4(u32 value)
{
  if ((value < gt_u32_from_ptr(gen_data_0056a1a0)) || (gt_u32_from_ptr(gen_data_0056a1a0) + 0x3fff < value))
  {
    gen_callee_00331254(value - 0x50);
    return;
  }
  gen_data_0056a198 = gen_callee_00476888();
  gen_data_0056a194 = (~(1 << (((value - gt_u32_from_ptr(gen_data_0056a1a0)) >> 9) & 0x1f))) & gen_data_0056a194;
  gen_callee_004768a8(gen_data_0056a198);
  return;
}
