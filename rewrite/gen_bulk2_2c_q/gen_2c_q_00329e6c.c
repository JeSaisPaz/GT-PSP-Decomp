/* GT PSP EBOOT 0x00329e6c - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00329e6c(void)
{
  u64 result;
  result = gen_callee_0032a05c();
  gen_data_00564d68 = (s32) result;
  gen_data_00564d6c = (s32) (((u64) result) >> 0x20);
  return;
}
