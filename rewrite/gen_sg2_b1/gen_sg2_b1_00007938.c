/* GT PSP EBOOT 0x00007938 - leaf helper */
#include "gen_sg2_b1.h"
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

u32 gen_sg2_b1_00007938(s32 value)
{
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue2 = 0.016666668f;
  fvalue4 = fvalue2;
  fvalue3 = 0.050000004f;
  fvalue = GenMulF(gt_fpu_cvt_s_w(*((s32 *) ((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, gen_ptr_004fbaac)) + 0xf0)))), 1e-06f);
  if ((fvalue < 0.016666668f) || ((fvalue4 = fvalue, fvalue < 0.050000004f)))
  {
    fvalue3 = fvalue4;
  }
  gen_callee_763173_003304e0(value);
  gen_callee_9708b3_00065444(fvalue3, value + 0x30);
  return gen_callee_811320_0033057c(value);
}
