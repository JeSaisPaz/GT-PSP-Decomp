/* GT PSP EBOOT 0x00236520 - leaf helper */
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

void gen_sg2_b6_00236520(float value, GenObj_sg2_b6_arg1_f2bc26 *value2, u32 value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  u32 result;
  if (value2->f_14 != 0)
  {
    gen_callee_e9103b_002364cc(value2->f_28, value2);
    if (0.0f < value2->f_28)
    {
      result = gen_callee_8c5b91_fixb44ec4_002b8a10(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, value2->f_28_ptr))), value, value2->f_14_u32, value3, value4);
      value2->f_18 = result;
    }
    else
    {
      result = gen_callee_eea631_002b8958(value, value2->f_14_u32, value3, value4, value);
      value2->f_18 = result;
    }
  }
  return;
}
