/* GT PSP EBOOT 0x00268158 - leaf helper */
#include "r5_up24.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

float r5_up24_00268158(GenObj_up24_arg0_4a082b *value)
{
  u64 result;
  result = gen_callee_b5068c_00373bf4(value->f_14);
  return gen_callee_775e54_0036dec8((s32) result, (s32) (((u64) result) >> 0x20));
}
