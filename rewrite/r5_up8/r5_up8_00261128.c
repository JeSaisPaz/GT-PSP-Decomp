/* GT PSP EBOOT 0x00261128 - leaf helper */
#include "r5_up8.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r5_up8_00261128(GenObj_up8_arg0_4f22c0 *object, void *object2)
{
  object->f_4_u8 = 5;
  GT_STORE_P(object->f_0 , gen_tbl_004ce958);
  object->f_4 = object->f_4 & 0xff;
  gen_callee_c80f7b_0026572c(((void *) object) + 8, object2);
  return;
}
