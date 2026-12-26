/* GT PSP EBOOT 0x0032d000 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032d000(GenObj_2c_r_arg0_9ef72c *value, u32 value2, void *value3, u32 value4)
{
  GenFrame_0032d000 frame;
  u32 word;
  s32 state;
  if (value4 < 0x101)
  {
    if ((((s32) value4) < 1) || ((word = 0, value3 != 0)))
    {
      state = gen_callee_0032b5ac(value, value2);
      word = 0;
      if (state != 0)
      {
        gen_callee_00332018(&frame.f_1d0, 0, 0x1a8);
        frame.f_1d0 = value2;
        if ((((s32) value4) >= 1) && (value3 != 0))
        {
          gen_callee_00375a88(frame.f_128, value3, value4);
        }
        frame.f_1c4 = value->f_a4;
        frame.f_1c8 = value->f_a0;
        frame.f_1cc = value4;
        gen_callee3_00378830(frame.f_1b8, ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 0x1c, 0x80);
        frame.f_2d8 = (u32) gen_callee_0032a05c();
        frame.f_2e0 = frame.f_1d0;
        frame.f_2dc = frame.f_1cc;
        frame.f_130 = frame.f_2d8;
        gen_callee2_00375a88(frame.f_2d0, frame.f_128, frame.f_1cc);
        state = gen_callee_0032c8fc(value, &frame.f_2e0, frame.f_2dc + 0x10, 3, 1, 0);
        if (state == 0)
        {
          word = 0;
        }
        else
        {
          gen_callee_0032b950(value, &frame.f_1d0);
          word = 1;
        }
      }
    }
  }
  else
  {
    word = 0;
  }
  return word;
}
