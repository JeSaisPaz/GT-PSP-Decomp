/* GT PSP EBOOT 0x002365bc - leaf helper */
#include "gen_sg2_b6.h"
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

void gen_sg2_b6_002365bc(float value, GenObj_sg2_b6_arg1_f2bc26 *value2, u32 value3, u32 value4, u32 value5_word)
{
  u8 value5 = (u8) value5_word;
  u32 result;
  if (value2->f_14 != 0)
  {
    gen_callee_e9103b_002364cc(value2->f_28, value2);
    if (0.0f < value2->f_28)
    {
      result = gen_callee_c6854d_fix8401c8_002b89d0(value2->f_14_u32, value3, value4, value5, value2->f_28, value);
      value2->f_18 = result;
    }
    else
    {
      result = gen_callee_cef1ca_002b8990(value2->f_14_u32, value3, value4, value5, value, value);
      value2->f_18 = result;
    }
  }
  return;
}
