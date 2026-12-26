/* GT PSP EBOOT 0x002f5f58 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f5f58(u32 value, u32 value2, u32 *object3)
{
  u32 result;
  (void) value;
  result = *object3;
  gen_callee_002f4904(result, object3);
  return gen_callee_002f5e88(result, value2, object3, 0);
}
