/* GT PSP EBOOT 0x003e1fd8 - leaf helper */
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

u32 gen_3d_retry_003e1fd8(GenVt_003e1fd8_value *value, u32 value2, u32 value3)
{
  GenFrame_003e1fd8 frame;
  (void) value2;
  gen_callee_d4a319_00272aa0(frame.f_20);
  GT_LOAD_FN(GenVfn_003e1fd8_1, value->f_14)(frame.f_20, 1, value3);
  return gen_callee_3403e7_002579ec(frame.f_20);
}
