/* GT PSP EBOOT 0x0033033c - leaf helper */
#include "gen_bulk2_2c_s.h"

s32 gen_2c_s_0033033c(GenObj_2c_s_arg0_b293d0 *object)
{
  GenFrame_0033033c frame;
  s32 state;
  GT_STORE_P(frame.f_30 , &frame.f_2c);
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  frame.f_2c = 0;
  frame.f_28 = 0;
  frame.f_24 = 0;
  frame.f_20 = 0;
  frame.f_1c = 0;
  state = gen_callee2_00476820(gen_arru8_004b1504, 0x2425818, &frame.f_30, 4, 0, 0);
  if (state == 0)
  {
    object->f_4 = frame.f_28;
    object->f_0 = frame.f_2c;
    object->f_c = frame.f_1c;
    object->f_8 = frame.f_20;
  }
  return state;
}
