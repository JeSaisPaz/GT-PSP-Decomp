/* GT PSP EBOOT 0x0036ae10 - combine low and high words while taking the sign bit from the fourth argument */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036ae10(u32 low_bits, u32 high_bits, u32 unused_word, u32 sign_source)
{
  (void)unused_word;
  return (((u64)((high_bits & 0x7fffffff) | (sign_source & 0x80000000))) << 32) | ((u32)low_bits);
}
