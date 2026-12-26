/* GT PSP EBOOT 0x0032f790 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0032f790(s32 value)
{
  GenFrame_0032f790 frame;
  s32 state;
  gen_data_0056520c = gen_data_0056520c + 1;
  if (gen_data_0056520c == 1)
  {
    label_1:
    do
    {
      state = gen_callee_00477108();
      if (state == 0)
      {
        state = gen_callee_00477128(2);
        if (state != 0)
          goto label_1;
      }
      if (gen_u8_00565210 == '\0')
      {
        state = gen_callee_00477140(1, gen_str_004b14e0);
        if (state != 0)
          goto label_1;
        gen_u8_00565210 = '\x01';
      }
      state = gen_callee_00477128(0x20);
      if (state != 0)
        goto label_1;
      frame.f_80 = 8;
      state = gen_callee_00477100(&frame.f_80);
      if (state != 0)
        goto label_1;
      if ((frame.f_7c & 0x10) == 0)
      {
        label_2:
        gen_callee_00477128(4);

        goto label_1;
      }
      if (value == 0)
      {
        return;
      }
      state = gen_callee_00476848(value, frame.f_78);
      if (state != 0)
        goto label_2;
      state = gen_callee_00477120();
    }
    while (state != 0);

  }
  return;
}
