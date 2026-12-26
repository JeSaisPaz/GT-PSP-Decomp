/* GT PSP EBOOT 0x00336710 - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_00336710(u32 value, void *value2)
{
  GenFrame_00336710 frame;
  u32 result;
  gen_callee_00339fd0(frame.f_80, 1, frame.f_50, 0x40);
  result = gen_callee_00332358(frame.f_80, value, value2);
  gen_callee_0033a06c(frame.f_80);
  gen_callee_0033a028(frame.f_80);
  return result;
}
