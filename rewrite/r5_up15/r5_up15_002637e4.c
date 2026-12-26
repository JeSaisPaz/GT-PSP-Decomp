/* GT PSP EBOOT 0x002637e4 - leaf helper */
#include "r5_up15.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up15_002637e4(GenObj_up15_arg0_000206 *object, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  object->f_4_u8 = 0x2b;
  object->f_8 = value3;
  object->f_c = value4;
  object->f_4 = object->f_4 & 0xff;
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004cef48);
  return;
}
