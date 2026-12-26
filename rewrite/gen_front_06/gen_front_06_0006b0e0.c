/* GT PSP EBOOT 0x0006b0e0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006b0e0(GenObj_front_06_arg0_3e8f86 *value)
{
  GenFrame_0006b0e0 frame;
  void *handle;
  handle = ((void *) value) + 0xc;
  if (((u8) value->f_140) != '\0')
  {
    gen_callee_fb11c3_0006e484(frame.f_a0, value);
    gen_callee_8cd0e1_0034a9cc(frame.f_a0, frame.f_a0, ((void *) value) + 0x190);
    gen_callee_3f0e56_002f0604(frame.f_60, handle);
    gen_callee_8cd0e1_0034a9cc(frame.f_60, frame.f_60, ((void *) value) + 0x150);
    gen_callee_2e2cf6_0006e8b0(value);
    gen_callee_2d8359_0034a734(frame.f_e0, frame.f_a0);
    gen_callee_6f265c_002f0478(GenBitsF32((u32) 0x3f800000), handle, frame.f_e0);
    gen_callee_2d8359_0034a734(frame.f_120, frame.f_60);
    gen_callee_1042a9_002f0504(handle, frame.f_120);
  }
  return;
}
