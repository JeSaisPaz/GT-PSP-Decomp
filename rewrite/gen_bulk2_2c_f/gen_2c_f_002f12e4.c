/* GT PSP EBOOT 0x002f12e4 - leaf helper */
#include "gen_bulk2_2c_f.h"

float gen_2c_f_002f12e4(u32 value, void *value2, GenObj_2c_f_arg2_2a07ef *value3)
{
  GenFrame_002f12e4 frame;
  float fvalue;
  float fvalue2;
  gen_callee_00356668(0, frame.f_34, value, 1, 1);
  fvalue2 = -1.0f;
  if (0.0f < frame.f_28)
  {
    gen_callee_0035675c(frame.f_40, value2);
    fvalue2 = frame.f_38;
    fvalue = (float) gen_callee_0043bb5c(frame.f_40, frame.f_34);
    fvalue2 = __builtin_fabsf((fvalue2 / fvalue) * (value3->f_38 / (frame.f_38 * frame.f_38)));
  }
  return fvalue2;
}
