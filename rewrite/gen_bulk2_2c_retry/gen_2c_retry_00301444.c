/* GT PSP EBOOT 0x00301444 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_00301444(GenObj_2c_retry_arg0_c08fb1 *value)
{
  GenFrame_00301444 frame;
  if ((value->f_e2 & 4) == 0)
  {
    gen_callee_a48e54_00356838(1.0f, 0.0f, 0.0f, 1.0f);
  }
  else
  {
    gen_callee_a48e54_00356838(0.0f, 1.0f, 0.0f, 1.0f);
  }
  gen_callee_219165_003529a0();
  frame.f_20 = gen_callee_027f75_00441f08(value, ((void *) value) + 0x20);
  gen_callee_cbac7c_00442184(frame.f_68, (s32) frame.f_20, (s32) (((u64) frame.f_20) >> 0x20));
  gen_callee_5999a8_003526bc(frame.f_68);
  gen_callee_af5483_003013e8(value->f_d8);
  gen_callee_68b778_00352940();
  return;
}
