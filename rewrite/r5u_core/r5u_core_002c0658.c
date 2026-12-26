/* GT PSP EBOOT 0x002c0658 - leaf helper */
#include "r5u_core.h"

void r5u_core_002c0658(void)
{
  u32 result;
  sceMp3TermResource();
  r5u_callee_0032ae2c(r5u_arrs32_004fbcb8);
  result = r5u_callee_003276f4(r5u_arru8_004fbcf4);
  r5u_callee3_00331254(result);
  return;
}
