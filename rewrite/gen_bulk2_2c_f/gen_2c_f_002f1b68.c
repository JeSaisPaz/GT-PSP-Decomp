/* GT PSP EBOOT 0x002f1b68 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f1b68(GenObj_2c_f_arg0_f43dd0 *value, u32 value2, u32 value3)
{
  GenFrame_002f1b68 frame;
  u16 result;
  if (value->f_9c != 0)
  {
    gen_callee_0034a648(frame.f_60);
    result = value->f_8c;
    gen_callee_0034a734(frame.f_a0, frame.f_60);
    gen_callee_002f1a4c(value, result, frame.f_a0, value2, value3);
  }
  return;
}
