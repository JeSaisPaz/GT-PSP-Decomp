/* GT PSP EBOOT 0x0037f1bc - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037f1bc(u32 value, u32 value2)
{
  u32 result;
  result = 0x80440010;
  if (value < 4)
  {
    result = gen_callee_00476bc0(((u32 *) gen_arru8_005700ec)[value], value2);
  }
  return result;
}
