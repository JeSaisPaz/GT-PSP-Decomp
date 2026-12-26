/* GT PSP EBOOT 0x0017f3d0 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017f3d0(Arg0Object_68c7e2 *value)
{
  u64 result;
  result = sceKernelGetSystemTimeWide_0032a05c();
  value->u64_d8 = result;
  return;
}
