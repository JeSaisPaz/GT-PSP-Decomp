/* GT PSP EBOOT 0x00282d34 - leaf helper */
#include "r5_up30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up30_00282d34(GenObj_up30_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d02b8);
  return gen_callee_27a4f7_00259638(object);
}
