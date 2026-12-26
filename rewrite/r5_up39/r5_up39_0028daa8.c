/* GT PSP EBOOT 0x0028daa8 - leaf helper */
#include "r5_up39.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up39_0028daa8(GenObj_up39_arg0_a31912 *object, u32 value2, void *value3)
{
  (void) value2;
  gen_callee_74e3aa_002595a0(object, value2);
  GT_STORE_P(object->f_0 , gen_tbl_004d03d8);
  return gen_callee_7e2e4b_0028e500(((void *) object) + 0x14, value3);
}
