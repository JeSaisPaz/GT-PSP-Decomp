/* GT PSP EBOOT 0x0007aef0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007aef0(GenObj_front_06_arg0_d22ddf *value, u32 value2, void *value3)
{
  GenFrame_0007aef0 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 state;
  s32 state2;
  u32 state3;
  float fvalue;
  u32 length;
  s32 state4;
  state = gen_callee_6fce6e_000669a0(value, 5);
  state2 = gen_callee_2c92fa_0006ca38(value->f_74 + 0x28, value2, value3);
  if ((state2 == 0) && ((state4 = gen_callee_3d0078_00080788(value->f_74 + 0x3c, value2, value3), state4 == 0)))
  {
    state3 = gen_callee_e67389_002be690(value3);
    if (state3 == 0x43525354)
    {
      gen_callee_ec17c4_002be730(frame.f_80, value3, 0);
      fvalue = gen_callee_cd9734_002be8e8(frame.f_80);
      gen_callee_a72509_002be6dc(frame.f_80);
      gen_callee_cba92f_0007dd04(fvalue, value->f_74_u32);
    }
    else
      if (state3 < 0x43525355)
    {
      if (state3 == 0x414e494d)
      {
        if (state != 0)
        {
          frame.f_74[0] = (frame.f_74[0] & 0xffffff1f) | 0x20;
          gen_callee_cd6ea9_0006b854(frame.f_74, value2, value3);
          gen_callee_aa99eb_0006b894(state, frame.f_74);
        }
      }
      else
        if (state3 == 0x434f5341)
      {
        gen_callee_ec17c4_002be730(frame.f_8c, value3, 0);
        fvalue = gen_callee_cd9734_002be8e8(frame.f_8c);
        gen_callee_a72509_002be6dc(frame.f_8c);
        gen_callee_9c151f_0007da5c(fvalue, value->f_74_u32);
      }
    }
    else
      if (state3 == 0x4357484c)
    {
      gen_callee_ec17c4_002be730(frame.f_84, value3, 0);
      gen_callee_96be46_002bea8c(frame.f_84, &frame.f_78, 0);
      gen_callee_a72509_002be6dc(frame.f_84);
      gen_callee_ec17c4_002be730(frame.f_88, value3, 1);
      gen_callee_fa27df_002be910(frame.f_88, frame.f_90, 0);
      gen_callee_a72509_002be6dc(frame.f_88);
      if (frame.f_78 != 0)
      {
        gen_callee_30d34d_0007dd84(value->f_74_u32, frame.f_78, frame.f_90[0]);
      }
    }
    else
      if (state3 == 0x494e544d)
    {
      gen_callee_ec17c4_002be730(frame.f_7c, value3, 0);
      length = gen_callee_0c5ea0_002be894(frame.f_7c);
      gen_callee_a72509_002be6dc(frame.f_7c);
      gen_callee_698461_0007dd28(value->f_74_u32, length);
    }
  }
  return;
}
