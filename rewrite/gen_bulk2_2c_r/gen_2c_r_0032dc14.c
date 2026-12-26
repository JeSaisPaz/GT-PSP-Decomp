/* GT PSP EBOOT 0x0032dc14 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032dc14(u32 value, GenObj_2c_r_arg1_06fa9e *object2, u32 value3)
{
  GenFrame_0032dc14 frame;
  s32 state;
  (void) value;
  if ((value3 < 6) || ((state = gen_callee_004771f0(&frame.f_20), state != 0)))
  {
    return 0;
  }
  object2->f_0 = frame.f_20;
  object2->f_5 = frame.f_1b;
  object2->f_4 = frame.f_1c;
  return 1;
}
