/* GT PSP EBOOT 0x0026138c - leaf helper */
#include "r5_up8.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r5_up8_0026138c(GenObj_up8_arg0_4f22c0 *object, u32 value2, void *value3)
{
  (void) value2;
  object->f_4_u8 = 7;
  GT_STORE_P(object->f_0 , gen_tbl_004ce9a8);
  object->f_4 = object->f_4 & 0xff;
  gen_callee_5943f9_0026572c(((void *) object) + 8, value2);
  gen_callee_c63218_00271d04(((void *) object) + 0xc, value3);
  gen_callee_dac411_00259438(((void *) object) + 0x18);
  return;
}
