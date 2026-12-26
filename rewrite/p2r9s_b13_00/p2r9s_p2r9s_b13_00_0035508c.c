/* GT PSP EBOOT 0x0035508c - leaf helper */
#include "p2r9s_b13_00.h"
void p2r9s_p2r9s_b13_00_0035508c(s32 value, s32 value2)
{
  gen_data_00568e60 = value + value2;
  gen_data_00568e54 = value;
  gen_data_00568e58 = value2;
  gen_data_00568e5c = value;
  gen_data_005690d0 = 0;
  if (gen_data_00568e64 == 0)
  {
    return;
  }
  GenSync(0);
  sceKernelDcacheWritebackAll_00476ad8();
  return;
}
