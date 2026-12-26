/* GT PSP EBOOT 0x0027708c - leaf helper */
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

void r5_up47_0027708c(GenObj_up47_arg0_a31912 *object, u32 value2, void *value3, void *value4)
{
  (void) value2;
  gen_callee_2effb3_00258fb8(object, value2);
  GT_STORE_P(object->f_0 , gen_tbl_004ce758);
  gen_callee_42f86d_00272abc(((void *) object) + 0x18, value3);
  gen_callee_42f86d_00272abc(((void *) object) + 0x1c, value4);
  return;
}
