/* GT PSP EBOOT 0x00099738 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00099738(float value_float, u32 value2, u32 value3, s32 value4, s32 value5, void *value6)
{
  u32 value = gt_fpu_bits(value_float);
  GenFrame_00099738 frame;
  u8 result;
  s32 state;
  u8 word;
  u8 word2;
  if (value6 != 0)
  {
    frame.f_3c = 0;
    frame.f_3b = 0;
    if (value4 != 0)
    {
      word2 = 0;
      frame.f_50 = value2;
      frame.f_4c = value3;
      frame.f_48 = value4;
      frame.f_44 = value5;
      frame.f_40 = value;
      result = gen_callee_de5132_000a0570(value4, value5);
      state = gen_callee_161c58_000a05b0(value4, value5);
      word = 0;
      if (state != 0)
      {
        word = 2;
      }
      state = gen_callee_a9ef2c_000a05f0(value4, value5);
      if (state != 0)
      {
        word2 = 4;
      }
      state = gen_callee_1204b0_0009f6c0(value4, value5);
      frame.f_3c = 0;
      if (state != 0)
      {
        frame.f_3c = 8;
      }
      frame.f_3c = ((frame.f_3c | word2) | result) | word;
      if (value5 != 0)
      {
        word2 = 0;
        result = gen_callee_de5132_000a0570(value5, value4);
        state = gen_callee_161c58_000a05b0(value5, value4);
        word = 0;
        if (state != 0)
        {
          word = 2;
        }
        state = gen_callee_a9ef2c_000a05f0(value5, value4);
        if (state != 0)
        {
          word2 = 4;
        }
        state = gen_callee_1204b0_0009f6c0(value5, value4);
        frame.f_3b = 0;
        if (state != 0)
        {
          frame.f_3b = 8;
        }
        frame.f_3b = ((frame.f_3b | word2) | result) | word;
      }
      gen_callee_113cb2_000996b8(value6, &frame.f_50);
    }
  }
  return;
}
