/* GT PSP EBOOT 0x0023d414 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mdomnodelist_0023d414(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0023d414 frame;
  (void) value;
  (void) value3;
  gen_callee_3fccac_0023ce90(frame.f_1c, value4);
  gen_callee_f5ec39_0023ccf8(&frame.f_20, value2);
  if (frame.f_20 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9bcc);
  }
  gen_callee_ed2bf9_0023d3b0(frame.f_20, frame.f_1c);
  gen_callee_5725f3_002579ec(&frame.f_20);
  return gen_callee_3403e7_002579ec(frame.f_1c);
}
