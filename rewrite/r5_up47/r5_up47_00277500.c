/* GT PSP EBOOT 0x00277500 - leaf helper */
#include "r5_up47.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up47_00277500(GenObj_up47_arg0_a31912 *object, u32 value2, void *value3)
{
  (void) value2;
  gen_callee_74e3aa_002595a0(object, value2);
  GT_STORE_P(object->f_0 , gen_tbl_004d00c8);
  gen_callee_711d37_002780f0(((void *) object) + 0x14, value3);
  return;
}
