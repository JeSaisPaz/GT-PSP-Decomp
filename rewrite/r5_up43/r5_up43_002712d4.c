/* GT PSP EBOOT 0x002712d4 - leaf helper */
#include "r5_up43.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up43_002712d4(GenObj_up43_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cfaa0);
  gen_callee_3403e7_002579ec(((void *) object) + 0x14);
  gen_callee_cf982f_00282d24(object);
  return gen_callee_5f5d22_00257c54(object, 0x18, 4);
}
