/* GT PSP EBOOT 0x002866d0 - leaf helper */
#include "r5_up34.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up34_002866d0(GenObj_up34_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cf438);
  gen_callee_3403e7_002579ec(((void *) object) + 0x1c);
  gen_callee_3403e7_002579ec(((void *) object) + 0x18);
  gen_callee_f50257_00259354(object);
  return gen_callee_5f5d22_00257c54(object, 0x20, 4);
}
