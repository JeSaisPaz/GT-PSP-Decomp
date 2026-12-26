/* GT PSP EBOOT 0x00311a98 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00311a98(s32 value)
{
  gen_callee_00309f38(gt_ptr_from_u32(value));
  gen_callee_00311988(value + 0xf8);
  gen_callee_00311a6c(value);
  return;
}
