/* GT PSP EBOOT 0x002b51d8 - leaf helper */
#include "r5_up92.h"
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

void r5_up92_002b51d8(GenObj_up92_arg0_4f9d26 *value, GenObj_up92_arg1_0127c7 *value2)
{
  u32 word;
  u32 word2;
  if ((value2 != 0) && (value2->f_a8 == 0))
  {
    word = value2->f_c8;
    word2 = value2->f_b8;
    value->f_c = 0;
    value->f_4 = word;
    value->f_8 = word2;
    gen_callee_e300d1_002b7984(value, 0);
    value->f_d = 1;
  }
  if (GT_LOAD_FN(GenVfn_002b51d8_1, value->f_1c) == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_002b51d8_1, value->f_1c)(value->f_20, value2);
  return;
}
