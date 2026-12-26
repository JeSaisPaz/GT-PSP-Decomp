/* GT PSP EBOOT 0x002ea490 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002ea490(void)
{
  if (gen_data_0053dfac != 0)
  {
    if ((-1) < gen_data_0053dfbc)
    {
      gen_data_0053dfb8 = 0;
      sceKernelSignalSema_00476a08(gen_data_0053dfc0, 1);
      sceKernelWaitThreadEnd_004769d8(gen_data_0053dfbc, 0);
      sceKernelDeleteThread_00476aa0(gen_data_0053dfbc);
      gen_data_0053dfbc = -1;
    }
    if ((-1) < gen_data_0053dfcc)
    {
      sceKernelDeleteEventFlag_004769c8(gen_data_0053dfcc);
      gen_data_0053dfcc = -1;
    }
    if ((-1) < gen_data_0053dfc8)
    {
      sceKernelDeleteSema_004769e0(gen_data_0053dfc8);
      gen_data_0053dfc8 = -1;
    }
    if ((-1) < gen_data_0053dfc4)
    {
      sceKernelDeleteSema_004769e0(gen_data_0053dfc4);
      gen_data_0053dfc4 = -1;
    }
    if ((-1) < gen_data_0053dfc0)
    {
      sceKernelDeleteSema_004769e0(gen_data_0053dfc0);
      gen_data_0053dfc0 = -1;
    }
    if (gen_data_0053dfd0 != 0)
    {
      FUN_5ca4_002d45c8(gen_data_0053dfd0);
      gen_data_0053dfd0 = 0;
    }
    gen_data_0053dfe4 = 0;
    gen_data_0053e000 = 0;
    gen_data_0053dfe8 = 0;
    gen_data_0053dfec = 0;
    gen_data_0053dff0 = 0;
    gen_data_0053dff4 = 0;
    gen_data_0053dff8 = 0;
    gen_data_0053dffc = 0;
  }
  return;
}
