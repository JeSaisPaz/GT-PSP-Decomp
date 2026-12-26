/* GT PSP EBOOT 0x002bbc8c - leaf helper */
#include "r5_up98.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up98_002bbc8c(GenObj_up98_arg0_f590d5 *object, u32 value2, u32 value3)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d2450);
  gen_callee_79e11c_00324d34(((void *) object) + 4);
  gen_callee_6c31f5_002bbc48(((void *) object) + 0x30, object, value2, 0);
  gen_callee_6c31f5_002bbc48(((void *) object) + 0x44, object, value3, 0);
  object->f_5d = 0;
  object->f_58 = 0;
  object->f_5c = 0;
  return;
}
