/* GT PSP EBOOT 0x002620ec - leaf helper */
#include "r5_up11.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up11_002620ec(GenObj_up11_arg0_0f5940 *object)
{
  object->f_4_u8 = 0x17;
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004cec28);
  object->f_4 = object->f_4 & 0xff;
  return;
}
