/* GT PSP EBOOT 0x00263244 - leaf helper */
#include "r5_up14.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up14_00263244(GenObj_up14_arg0_4f22c0 *object, void *object2)
{
  object->f_4_u8 = 0x27;
  GT_STORE_P(object->f_0 , gen_tbl_004ceea8);
  object->f_4 = object->f_4 & 0xff;
  gen_callee_d3702f_00384f44(((void *) object) + 8, object2);
  return;
}
