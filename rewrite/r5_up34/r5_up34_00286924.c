/* GT PSP EBOOT 0x00286924 - leaf helper */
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

void r5_up34_00286924(GenObj_up34_arg0_5cf40f *object, GenObj_up34_arg1_f809e4 *value2)
{
  u32 word;
  gen_callee_b94d77_002742d8(object, value2);
  word = value2->f_1c;
  object->f_18 = value2->f_18;
  object->f_1c = word;
  GT_STORE_P(object->f_0 , gen_tbl_004cf300);
  return;
}
