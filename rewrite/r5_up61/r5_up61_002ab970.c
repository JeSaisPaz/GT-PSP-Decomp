/* GT PSP EBOOT 0x002ab970 - leaf helper */
#include "r5_up61.h"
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

void r5_up61_002ab970(GenObj_up61_arg0_aae834 *object, void *value2, u32 value3)
{
  gen_callee_d357c2_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cf150);
  gen_callee_87e217_00384f44(((void *) object) + 0x14, value2);
  object->f_18 = value3;
  return;
}
