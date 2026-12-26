/* GT PSP EBOOT 0x001c0aa0 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c0aa0(u32 value, u32 *object2, u32 *object3)
{
  u32 result;
  u32 call_result;
  (void) value;
  result = FUN_00351100();
  *object2 = result;
  call_result = FUN_00351108();
  *object3 = call_result;
  return call_result;
}
