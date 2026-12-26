/* GT PSP EBOOT 0x002647d8 - leaf helper */
#include "r5_up19.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up19_002647d8(GenObj_up19_arg0_0f5940 *object)
{
  object->f_4_u8 = 0x3d;
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004cf548);
  object->f_4 = object->f_4 & 0xff;
  return;
}
