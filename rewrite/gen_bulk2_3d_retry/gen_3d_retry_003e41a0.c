/* GT PSP EBOOT 0x003e41a0 - leaf helper */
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

void gen_3d_retry_003e41a0(GenObj_3d_retry_arg0_480550 *value, u32 value2)
{
  GenFrame_003e41a0 frame;
  s32 word;
  s32 offset;
  gen_callee_a0f094_001d36a8(frame.f_70);
  offset = value->f_ac;
  word = (offset - value->f_a8) >> 5;
  GT_STORE_P(frame.f_70[0] , gen_tbl_004cbf88);
  frame.f_30 = 0x3f800000;
  frame.f_20 = 0xffffffff;
  frame.f_44 = 0x3f800000;
  frame.f_48 = 0x3f800000;
  frame.f_4c = 0x3f800000;
  frame.f_50 = 0x3f800000;
  frame.f_40 = 0xffffffff;
  frame.f_24 = 0x3f800000;
  frame.f_28 = 0x3f800000;
  frame.f_2c = 0x3f800000;
  if (value2 < ((u32) (word * (-0x55555555))))
  {
    gen_callee_e09bc4_003e2244(&value->f_a8, value->f_a8 + (value2 * 0x60), offset);
  }
  else
  {
    gen_callee_d94e66_003e3dcc(&value->f_a8, offset, value2 + (word * 0x55555555), frame.f_70);
  }
  GT_STORE_P(frame.f_70[0] , gen_tbl_004cbf88);
  gen_callee_8c3a4a_001d2684(frame.f_70);
  return;
}
