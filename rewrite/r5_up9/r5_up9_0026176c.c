/* GT PSP EBOOT 0x0026176c - leaf helper */
#include "r5_up9.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r5_up9_0026176c(GenObj_up9_arg0_4f22c0 *object, u32 value2, void *value3, void *value4)
{
  object->f_4_u8 = 0xb;
  GT_STORE_P(object->f_0 , gen_tbl_004cea48);
  object->f_4 = object->f_4 & 0xff;
  gen_callee_b60b47_00271d04(((void *) object) + 8, value2);
  gen_callee_8df3e8_0026572c(((void *) object) + 0x14, value3);
  gen_callee_8df3e8_0026572c(((void *) object) + 0x18, value4);
  return;
}
