/* GT PSP EBOOT 0x0032a2e4 - leaf helper */
#include "gen_bulk2_2c_r.h"

s32 gen_2c_r_0032a2e4(u32 *object, u32 value2)
{
  u32 result;
  u32 result2;
  result2 = *object;
  result = gen_callee_0032a2c0(value2);
  return gen_callee_00476a50(result2, result);
}
