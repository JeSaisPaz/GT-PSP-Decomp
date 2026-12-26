/* GT PSP EBOOT 0x00264620 - leaf helper */
#include "r5_up19.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up19_00264620(GenObj_up19_arg0_000206 *object, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  object->f_4_u8 = 0x3b;
  object->f_8 = value3;
  object->f_c = value4;
  object->f_4 = object->f_4 & 0xff;
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004cf2d8);
  return;
}
