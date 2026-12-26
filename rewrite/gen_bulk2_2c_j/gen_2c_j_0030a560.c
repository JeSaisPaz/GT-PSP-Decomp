/* GT PSP EBOOT 0x0030a560 - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 gen_2c_j_0030a560(GenObj_2c_j_arg0_ad10f4 *value, GenObj_2c_j_arg1_2f1b3b *value2)
{
  gen_callee_00330888(((void *) value) + 4);
  GT_STORE_P(value2->f_58 , value);
  gen_callee_0031bbec(((void *) value) + 0xf8, ((void *) value2) + 0x5c);
  value->f_a4 = 0;
  return gen_callee_00330b24(((void *) value) + 4);
}
