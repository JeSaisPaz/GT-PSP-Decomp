/* GT PSP EBOOT 0x0007c0f4 - leaf helper */
#include "gen_sg2_c3.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c3_0007c0f4(GenObj_sg2_c3_arg0_8c1689 *value, u32 value2, void *value3)
{
  GenFrame_0007c0f4 frame;
  s32 state;
  void *handle;
  u32 state2;
  state = gen_callee_b92f15_0006ca38(value->f_74 + 0x3c, value2, value3);
  if ((state == 0) && ((state = gen_callee_3d0078_00080788(value->f_74 + 0x28, value2, value3), state == 0)))
  {
    gen_callee_d2921a_002be6d4(frame.f_6c, 0);
    handle = gen_callee_c35605_000669a0(value, 5);
    state = gen_callee_473dd4_003a0a78(handle);
    state2 = gen_callee_e67389_002be690(value3);
    if (state2 == 0x4d564152)
    {
      gen_callee_ec17c4_002be730(frame.f_7c, value3, 0);
      gen_callee_54fb1f_fix109a47_002be964(frame.f_7c, &frame.f_68, 0);
      gen_callee_a72509_002be6dc(frame.f_7c);
      gen_callee_06d462_fix716aa0_000812b4(value->f_74 + 4, GT_LOAD_P(void, frame.f_68));
    }
    else
      if (state2 < 0x4d564153)
    {
      if ((state2 == 0x414e494d) && (state != 0))
      {
        frame.f_64[0] = (frame.f_64[0] & 0xffffff1f) | 0x20;
        gen_callee_cd6ea9_0006b854(frame.f_64, value2, value3);
        gen_callee_aa99eb_0006b894(state, frame.f_64);
      }
    }
    else
      if (state2 == 0x534c4f44)
    {
      gen_callee_ec17c4_002be730(frame.f_74, value3, 0);
      gen_callee_d5c0e1_002be910(frame.f_74, frame.f_80, 0);
      gen_callee_a72509_002be6dc(frame.f_74);
      gen_callee_ec17c4_002be730(frame.f_78, value3, 1);
      gen_callee_54fb1f_fix109a47_002be964(frame.f_78, &frame.f_68, 0);
      gen_callee_a72509_002be6dc(frame.f_78);
      handle = (void *) 0xffffffff;
      if (frame.f_80[0] != '\0')
      {
        handle = GT_LOAD_P(void, frame.f_68);
      }
      gen_callee_fab5aa_000812dc(value->f_74 + 4, handle);
    }
    else
      if (state2 == 0x54574c4d)
    {
      gen_callee_ec17c4_002be730(frame.f_70, value3, 0);
      gen_callee_d5c0e1_002be910(frame.f_70, frame.f_80, 1);
      gen_callee_a72509_002be6dc(frame.f_70);
      gen_callee_2d4767_00081288(value->f_74 + 4, frame.f_80[0]);
    }
    gen_callee_a72509_002be6dc(frame.f_6c);
  }
  return;
}
