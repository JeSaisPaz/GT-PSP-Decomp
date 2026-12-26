/* GT PSP EBOOT 0x0030d434 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_0030d434(s32 value, GenObj_2c_k_arg1_ad10f4 *value2)
{
  gen_callee2_00330888(value + 0x14);
  gen_callee_00330888(((void *) value2) + 4);
  gen_callee_0031bcd4(value + 0x4c, ((void *) value2) + 0x3c);
  value2->f_a4 = 0;
  gen_callee2_00330b24(((void *) value2) + 4);
  gen_callee3_00330b24(value + 0x14);
  return;
}
