/* GT PSP EBOOT 0x0006a0e0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006a0e0(GenObj_front_06_arg0_61f7fe *value, u32 value2, void *value3)
{
  GenFrame_0006a0e0 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 offset;
  u32 state;
  s32 state2;
  offset = gen_callee_a62948_000671cc(value->f_1c, value2, value3);
  if (offset == 0)
  {
    offset = gen_callee_b20ef2_00066fa8(value->f_1c);
    offset = offset + 4;
    frame.f_64 = 0;
    state = gen_callee_e67389_002be690(value3);
    if (state == 0x4c495444)
    {
      gen_callee_ec17c4_002be730(frame.f_94, value3, 0);
      state2 = gen_callee_baebd9_002be8b8(frame.f_94);
      gen_callee_a72509_002be6dc(frame.f_94);
      gen_callee_ec17c4_002be730(frame.f_98, value3, 1);
      frame.f_70 = gen_callee_cd9734_002be8e8(frame.f_98);
      gen_callee_a72509_002be6dc(frame.f_98);
      gen_callee_ec17c4_002be730(frame.f_9c, value3, 2);
      frame.f_6c = gen_callee_cd9734_002be8e8(frame.f_9c);
      gen_callee_a72509_002be6dc(frame.f_9c);
      gen_callee_ec17c4_002be730(frame.f_a0, value3, 3);
      frame.f_68 = gen_callee_cd9734_002be8e8(frame.f_a0);
      gen_callee_a72509_002be6dc(frame.f_a0);
      if (state2 == 0)
      {
        gen_callee_8d75d1_00078aa0(offset, &frame.f_70);
      }
    }
    else
      if (state < 0x4c495445)
    {
      if (state == 0x414e494d)
      {
        offset = gen_callee_6fce6e_000669a0(value, 5);
        if (offset != 0)
        {
          frame.f_60[0] = (frame.f_60[0] & 0xffffff1f) | 0x40;
          gen_callee_cd6ea9_0006b854(frame.f_60, value2, value3);
          gen_callee_aa99eb_0006b894(offset, frame.f_60);
        }
      }
      else
        if (state == 0x4c495441)
      {
        gen_callee_ec17c4_002be730(frame.f_a4, value3, 0);
        state2 = gen_callee_baebd9_002be8b8(frame.f_a4);
        gen_callee_a72509_002be6dc(frame.f_a4);
        gen_callee_ec17c4_002be730(frame.f_a8, value3, 1);
        frame.f_70 = gen_callee_cd9734_002be8e8(frame.f_a8);
        gen_callee_a72509_002be6dc(frame.f_a8);
        gen_callee_ec17c4_002be730(frame.f_ac, value3, 2);
        frame.f_6c = gen_callee_cd9734_002be8e8(frame.f_ac);
        gen_callee_a72509_002be6dc(frame.f_ac);
        gen_callee_ec17c4_002be730(frame.f_b0, value3, 3);
        frame.f_68 = gen_callee_cd9734_002be8e8(frame.f_b0);
        gen_callee_a72509_002be6dc(frame.f_b0);
        if (state2 == 0)
        {
          gen_callee_60b750_0007890c(offset, &frame.f_70);
        }
      }
    }
    else
      if (state == 0x4c495453)
    {
      gen_callee_ec17c4_002be730(frame.f_84, value3, 0);
      state2 = gen_callee_baebd9_002be8b8(frame.f_84);
      gen_callee_a72509_002be6dc(frame.f_84);
      gen_callee_ec17c4_002be730(frame.f_88, value3, 1);
      frame.f_70 = gen_callee_cd9734_002be8e8(frame.f_88);
      gen_callee_a72509_002be6dc(frame.f_88);
      gen_callee_ec17c4_002be730(frame.f_8c, value3, 2);
      frame.f_6c = gen_callee_cd9734_002be8e8(frame.f_8c);
      gen_callee_a72509_002be6dc(frame.f_8c);
      gen_callee_ec17c4_002be730(frame.f_90, value3, 3);
      frame.f_68 = gen_callee_cd9734_002be8e8(frame.f_90);
      gen_callee_a72509_002be6dc(frame.f_90);
      if (state2 == 0)
      {
        gen_callee_29f170_00078ac8(offset, &frame.f_70);
      }
    }
    else
      if (state == 0x4c495456)
    {
      gen_callee_ec17c4_002be730(frame.f_74, value3, 0);
      state2 = gen_callee_baebd9_002be8b8(frame.f_74);
      gen_callee_a72509_002be6dc(frame.f_74);
      gen_callee_ec17c4_002be730(frame.f_78, value3, 1);
      frame.f_70 = gen_callee_cd9734_002be8e8(frame.f_78);
      gen_callee_a72509_002be6dc(frame.f_78);
      gen_callee_ec17c4_002be730(frame.f_7c, value3, 2);
      frame.f_6c = gen_callee_cd9734_002be8e8(frame.f_7c);
      gen_callee_a72509_002be6dc(frame.f_7c);
      gen_callee_ec17c4_002be730(frame.f_80, value3, 3);
      frame.f_68 = gen_callee_cd9734_002be8e8(frame.f_80);
      gen_callee_a72509_002be6dc(frame.f_80);
      if (state2 == 0)
      {
        gen_callee_3c414e_00078a78(offset, &frame.f_70);
      }
      else
      {
        gen_callee_d1ccab_00078930(offset, &frame.f_70);
      }
    }
  }
  return;
}
