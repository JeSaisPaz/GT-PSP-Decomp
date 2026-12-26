/* GT PSP EBOOT 0x002639b8 - leaf helper */
#include "r5_up16.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up16_002639b8(GenObj_up16_arg0_e3e760 *object, u32 value2, u8 value3)
{
  object->f_4_u8 = 0x2d;
  object->f_c = value3;
  object->f_4 = object->f_4 & 0xff;
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004cef98);
  object->f_8 = value2;
  return;
}
