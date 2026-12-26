/* GT PSP EBOOT 0x0021cd48 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mstreamplayer_0021cd48(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_0021cd48 frame;
  gen_callee_df69ad_0021ccc8(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a67f4);
  }
  gen_callee_c51291_0021c858(frame.f_20[0]);
  return gen_callee_5725f3_002579ec(frame.f_20);
}
