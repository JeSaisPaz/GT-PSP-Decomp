/* GT PSP EBOOT 0x0006e8c0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006e8c0(GenObj_front_06_arg0_eace10 *value, u32 value2)
{
  GenFrame_0006e8c0 frame;
  if (((u8) value->f_74) != '\0')
  {
    gen_callee_2d8359_0034a734(frame.f_50, ((void *) value) + 0x80);
    gen_callee_38ccff_002f0478(GenBitsF32((u32) 0x3f800000), value2, frame.f_50);
    gen_callee_2d8359_0034a734(frame.f_90, ((void *) value) + 0xc0);
    gen_callee_e33efd_002f0504(value2, frame.f_90);
    value->f_74_u8 = 0;
  }
  return;
}
