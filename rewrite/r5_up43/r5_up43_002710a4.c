/* GT PSP EBOOT 0x002710a4 - leaf helper */
#include "r5_up43.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up43_002710a4(s32 value, s32 *object2, u32 value3, u32 value4)
{
  GenFrame_002710a4 frame;
  s32 state;
  state = *object2;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004acd10);
  }
  gen_callee_d4a319_00272aa0(frame.f_30);
  gen_callee_28c891_0025edc8(state, value + 0x14, frame.f_30, value3, value4);
  return gen_callee_3403e7_002579ec(frame.f_30);
}
