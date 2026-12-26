/* GT PSP EBOOT 0x0027d1e0 - leaf helper */
#include "r5_up51.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up51_0027d1e0(GenObj_up51_arg0_765fcb *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b4798);
  gen_callee_3403e7_002579ec(((void *) object) + 0x30);
  gen_callee_3403e7_002579ec(((void *) object) + 0x2c);
  gen_callee_761f0a_00424648(((void *) object) + 0x14, object->f_1c);
  gen_callee_cf9bd4_002740b0(object);
  return gen_callee_5f5d22_00257c54(object, 0x34, 4);
}
