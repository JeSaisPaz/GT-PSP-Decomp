/* GT PSP EBOOT 0x000671cc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_000671cc(u32 value, u32 value2, void *value3)
{
  GenFrame_000671cc frame;
  s32 state;
  u32 result;
  u32 result2;
  u32 result3;
  (void) value2;
  state = gen_callee_e67389_002be690(value3);
  if (state == 0x45534947)
  {
    gen_callee_ec17c4_002be730(frame.f_28, value3, 0);
    result = gen_callee_baebd9_002be8b8(frame.f_28);
    gen_callee_a72509_002be6dc(frame.f_28);
    gen_callee_ec17c4_002be730(frame.f_2c, value3, 1);
    result2 = gen_callee_68126d_002be900(frame.f_2c);
    gen_callee_a72509_002be6dc(frame.f_2c);
    gen_callee_ec17c4_002be730(frame.f_30, value3, 2);
    result3 = gen_callee_68126d_002be900(frame.f_30);
    gen_callee_a72509_002be6dc(frame.f_30);
    gen_callee_990520_000671ac(value, result, result2, result3);
  }
  return (u8) (state == 0x45534947);
}
