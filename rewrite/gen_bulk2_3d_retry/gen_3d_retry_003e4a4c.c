/* GT PSP EBOOT 0x003e4a4c - leaf helper */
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

void gen_3d_retry_003e4a4c(GenObj_3d_retry_arg0_480550 *value, u32 value2)
{
  GenFrame_003e4a4c frame;
  s32 offset;
  u32 offset2;
  gen_callee_a0f094_001d36a8(frame.f_60);
  GT_STORE_P(frame.f_60[0] , gen_tbl_004cbc90);
  gen_callee_c3b589_001f609c(frame.f_40);
  gen_callee_c3b589_001f609c(frame.f_30);
  offset = value->f_ac;
  offset2 = (offset - value->f_a8) >> 6;
  if (value2 < offset2)
  {
    gen_callee_59d010_003e1cb8(&value->f_a8, value->f_a8 + (value2 * 0x40), offset);
  }
  else
  {
    gen_callee_420422_003e4700(&value->f_a8, offset, value2 - offset2, frame.f_60);
  }
  GT_STORE_P(frame.f_60[0] , gen_tbl_004cbc90);
  gen_callee_66a530_001f5b74(frame.f_30);
  gen_callee_66a530_001f5b74(frame.f_40);
  gen_callee_8c3a4a_001d2684(frame.f_60);
  return;
}
