/* GT PSP EBOOT 0x0026445c - leaf helper */
#include "r5_up18.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up18_0026445c(GenObj_up18_arg0_0f5940 *object)
{
  object->f_4_u8 = 0x39;
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004cf288);
  object->f_4 = object->f_4 & 0xff;
  return;
}
