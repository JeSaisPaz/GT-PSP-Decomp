/* GT PSP EBOOT 0x00329d88 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_00329d88(void)
{
  if ((-1) < ((s32) gen_data_004dcc78))
  {
    scePowerUnregisterCallback_00476f68(gen_data_004dcc78);
    gen_data_004dcc78 = -1;
  }
  if (0 < ((s32) gen_data_00564d64))
  {
    sceKernelDeleteCallback_004769c0(gen_data_00564d64);
    gen_data_00564d64 = 0;
  }
  return;
}
