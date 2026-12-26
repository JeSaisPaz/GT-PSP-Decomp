/* GT PSP EBOOT 0x002635b8 - leaf helper */
#include "r5_up15.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up15_002635b8(GenObj_up15_arg0_4f22c0 *object, void *object2)
{
  object->f_4_u8 = 0x29;
  GT_STORE_P(object->f_0 , gen_tbl_004ceef8);
  object->f_4 = object->f_4 & 0xff;
  gen_callee_6239e4_0028c480(((void *) object) + 8, object2);
  return;
}
