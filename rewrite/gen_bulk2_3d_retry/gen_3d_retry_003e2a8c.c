/* GT PSP EBOOT 0x003e2a8c - leaf helper */
#include "gen_bulk2_3d_retry.h"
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

void gen_3d_retry_003e2a8c(GenObj_3d_retry_arg0_480550 *value, u32 value2)
{
  GenFrame_003e2a8c frame;
  s32 word;
  s32 offset;
  gen_callee_a0f094_001d36a8(frame.f_40);
  offset = value->f_ac;
  word = (offset - value->f_a8) >> 4;
  GT_STORE_P(frame.f_40[0] , gen_tbl_004c9e00);
  frame.f_20 = 0;
  frame.f_1c = 0;
  frame.f_18 = 0;
  frame.f_14 = 0;
  if (value2 < ((u32) (word * (-0x55555555))))
  {
    gen_callee_a787b8_003e1a78(&value->f_a8, value->f_a8 + (value2 * 0x30), offset);
  }
  else
  {
    gen_callee_6378d9_003e2708(&value->f_a8, offset, value2 + (word * 0x55555555), frame.f_40);
  }
  GT_STORE_P(frame.f_40[0] , gen_tbl_004c9e00);
  gen_callee_8c3a4a_001d2684(frame.f_40);
  return;
}
