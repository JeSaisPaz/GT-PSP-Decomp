/* GT PSP EBOOT 0x002cc93c - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cc93c(void)
{
  void *handle;
  gen_callee_0032a0b0();
  handle = gen_callee_00331214();
  gen_callee_003304e0(handle);
  do
  {
    sceKernelExitGame();
  }
  while (1);
}
