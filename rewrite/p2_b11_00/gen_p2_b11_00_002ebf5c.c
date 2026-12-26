/* GT PSP EBOOT 0x002ebf5c - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002ebf5c(void)
{
  FUN_002ec910(0);
  if ((-1) < gen_data_0053e008)
  {
    sceKernelDeleteSema_004769e0(gen_data_0053e008);
    gen_data_0053e008 = -1;
  }
  if ((-1) < gen_data_0053e00c)
  {
    sceKernelDeleteEventFlag_004769c8(gen_data_0053e00c);
    gen_data_0053e00c = -1;
  }
  if (gen_data_0053e010 != 0)
  {
    FUN_a7cb_002d45c8(gen_data_0053e010);
    gen_data_0053e014 = 0;
    gen_data_0053e010 = 0;
  }
  return;
}
