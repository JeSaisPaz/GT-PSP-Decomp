/* GT PSP EBOOT 0x00286970 - leaf helper */
#include "r5_up35.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_up35_arg1_f809e4 *r5_up35_00286970(GenObj_up35_arg1_f809e4 *value, GenObj_up35_arg1_f809e4 *value2)
{
  u32 word;
  if (value != value2)
  {
    gen_callee_17c4e0_002741d4(value, value2);
    word = value2->f_1c;
    value->f_18 = value2->f_18;
    value->f_1c = word;
  }
  return value;
}
