/* GT PSP EBOOT 0x003333ec - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_003333ec(u32 value, u32 value2, void *value3)
{
  GenFrame_003333ec frame;
  u32 result;
  gen_callee_00333314(frame.f_40, value);
  result = gen_callee_00332358(frame.f_40, value2, value3);
  *GT_LOAD_P(u8, frame.f_20) = 0;
  gen_callee_00333364(frame.f_40);
  return result;
}
