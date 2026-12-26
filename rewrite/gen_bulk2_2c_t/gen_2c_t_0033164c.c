/* GT PSP EBOOT 0x0033164c - leaf helper */
#include "gen_bulk2_2c_t.h"

u32 gen_2c_t_0033164c(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0033164c frame;
  u32 result;
  u32 result2;
  result = gen_callee_00476888();
  frame.f_30 = value;
  frame.f_2c = value2;
  frame.f_28 = value3;
  frame.f_24 = value4;
  result2 = gen_callee_00331598(&frame.f_30);
  gen_callee_004768a8(result);
  return result2;
}
