/* GT PSP EBOOT 0x002c05f4 - leaf helper */
#include "r5u_core.h"

s32 r5u_core_002c05f4(void)
{
  s32 result;
  u32 result2;
  result = r5u_callee_004161b8(r5u_arru8_004fbd10);
  result2 = r5u_callee_003274d8(0x80, result * 0x9a00);
  r5u_callee_00327760(r5u_arrs32_004fbcf4, result2, result * 0x9a00, 0x9a00);
  r5u_callee_0032aeb8(r5u_arrs32_004fbcb8);
  return sceMp3InitResource();
}
