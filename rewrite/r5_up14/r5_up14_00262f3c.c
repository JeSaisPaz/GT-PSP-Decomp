/* GT PSP EBOOT 0x00262f3c - leaf helper */
#include "r5_up14.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up14_00262f3c(GenObj_up14_arg0_4f22c0 *object, void *object2)
{
  object->f_4_u8 = 0x25;
  GT_STORE_P(object->f_0 , gen_tbl_004cee58);
  object->f_4 = object->f_4 & 0xff;
  gen_callee_8adeab_00271d04(((void *) object) + 8, object2);
  return;
}
