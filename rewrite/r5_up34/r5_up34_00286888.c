/* GT PSP EBOOT 0x00286888 - leaf helper */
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

void r5_up34_00286888(GenObj_up34_arg0_5cf40f *object, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  gen_callee_d357c2_00272acc(object);
  object->f_18 = value3;
  object->f_1c = value4;
  GT_STORE_P(object->f_0 , gen_tbl_004cf300);
  return;
}
