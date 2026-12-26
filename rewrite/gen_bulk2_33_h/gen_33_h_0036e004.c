/* GT PSP EBOOT 0x0036e004 - pack four operation words for the single-precision converter */
#include "gen_bulk2_33_h.h"

float gen_33_h_0036e004(u32 value_class, u32 sign, u32 exponent, u32 packed_mantissa)
{
  u32 operation_words[4];
  operation_words[0] = value_class;
  operation_words[1] = sign;
  operation_words[2] = exponent;
  operation_words[3] = packed_mantissa;
  return gen_callee_0036e564(operation_words);
}
