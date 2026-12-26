/* GT PSP EBOOT 0x0030cdc4 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030cdc4(s32 value, GenObj_2c_j_arg1_ad10f4 *value2)
{
  gen_callee2_00330888(value + 0x14);
  gen_callee_0031bcd4(value + 0x40, ((void *) value2) + 0x3c);
  gen_callee_00330888(((void *) value2) + 4);
  value2->f_a4 = 1;
  gen_callee2_0031bbec(value + 0x4c, ((void *) value2) + 0x3c);
  gen_callee_00330b24(((void *) value2) + 4);
  gen_callee2_00324c74(value + 100);
  gen_callee3_00330b24(value + 0x14);
  return;
}
