/* GT PSP EBOOT 0x0032fa7c - leaf helper */
#include "gen_bulk2_2c_s.h"

u32 gen_2c_s_0032fa7c(u32 value)
{
  u32 result;
  gen_callee_00330d40(gen_arrs32_00565214);
  result = gen_callee_0032f898(value);
  gen_callee2_00330d80(gen_arrs32_00565214);
  return (~result) >> 0x1f;
}
