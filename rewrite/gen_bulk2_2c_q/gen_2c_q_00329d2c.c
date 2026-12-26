/* GT PSP EBOOT 0x00329d2c - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00329d2c(void)
{
  if (((s32) gen_data_00564d64) < 1)
  {
    gen_data_00564d64 = gen_callee_0032acac(gen_str_004b146c, gt_u32_from_ptr((const void *)gen_func_00329c98), 0);
    gen_data_004dcc78 = gen_callee_00476f60(0xffffffff, gen_data_00564d64);
  }
  return;
}
