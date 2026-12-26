/* GT PSP EBOOT 0x00327918 - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00327918(GenObj_2c_q_arg0_8a39eb *value, void *value2)
{
  GenFrame_00327918 frame;
  value->f_28 = 1;
  gen_callee_00336410(&frame.f_20, value2, 4);
  value->f_38 = 0;
  value->f_34 = frame.f_1c;
  value->f_44 = frame.f_20 + frame.f_1c;
  value->f_2c = frame.f_20;
  value->f_30 = frame.f_1c;
  value->f_3c = frame.f_20;
  value->f_40 = 0;
  value->f_48 = 0;
  value->f_4c = 0;
  return;
}
