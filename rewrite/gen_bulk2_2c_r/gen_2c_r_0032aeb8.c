/* GT PSP EBOOT 0x0032aeb8 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032aeb8(GenObj_2c_r_arg0_45c7ef *object)
{
  GenFrame_0032aeb8 frame;
  s32 state;
  if (object->f_0 == 1)
  {
    if (object->f_8 != 0)
    {
      GT_STORE_P(frame.f_120 , frame.f_114);
      frame.f_11c = 0x100;
      frame.f_118 = 0;
      frame.f_114[0] = 0;
      gen_callee_0031f928(&frame.f_120, gen_arrs8_004b1488);
      gen_callee_0031fa70(&frame.f_120, object->f_8);
      gen_callee_00318d8c(&frame.f_120, gen_arru8_0048fa74);
      gen_callee_0030ab48(GT_LOAD_P(void, frame.f_120), frame.f_220, 0x100);
      while (state = gen_callee_00476900(frame.f_220, 0, 0), state < 1)
      {
        gen_callee2_0032a064(state);
      }

      object->f_10 = state;
      gen_callee_004768e8(state, 0, 0, 0, 0);
      object->f_4 = 1;
    }
  }
  else
    if ((((object->f_0 == 2) && ((state = gen_callee_00477168(object->f_c), state != (-0x7feeeefe)))) && (state != (-0x7ffdfec7))) && ((-1) < state))
  {
    object->f_4 = 1;
  }
  return;
}
