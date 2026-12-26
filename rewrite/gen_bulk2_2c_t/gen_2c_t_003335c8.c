/* GT PSP EBOOT 0x003335c8 - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_003335c8(u32 value, u32 value2, u32 value3, void *value4)
{
  GenFrame_003335c8 frame;
  u32 result;
  gen_callee_0033349c(frame.f_40, value, value2);
  result = gen_callee_00332358(frame.f_40, value3, value4);
  if (frame.f_1c == 0)
  {
    result = 0xffffffff;
  }
  else
  {
    *GT_LOAD_P(u8, frame.f_20) = 0; /* sb: terminates the formatted string */
  }
  gen_callee_003334fc(frame.f_40);
  return result;
}
