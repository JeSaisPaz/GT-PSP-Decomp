/* GT PSP EBOOT 0x00263db8 - leaf helper */
#include "r5_up17.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up17_00263db8(GenObj_up17_arg0_000206 *object, u32 value2, u32 value3)
{
  object->f_4_u8 = 0x31;
  object->f_c = value3;
  object->f_4 = object->f_4 & 0xff;
  GT_STORE_P(object->f_0_ptr3 , (void *) gen_tbl_004cf038);
  object->f_8 = value2;
  return;
}
