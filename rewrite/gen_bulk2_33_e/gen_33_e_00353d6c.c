/* GT PSP EBOOT 0x00353d6c - leaf helper */
#include "gen_bulk2_33_e.h"

u32 gen_33_e_00353d6c(float red, float green, float blue)
{
  u32 result;
  result = gen_callee_00353e40(red, green, blue, 1.0f);
  return gen_callee_00353d40(result);
}
