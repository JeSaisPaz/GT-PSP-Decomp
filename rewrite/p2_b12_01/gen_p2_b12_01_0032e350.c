/* GT PSP EBOOT 0x0032e350 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0032e350(void)
{
  if ((-1) < ((s32) gen_data_004dcc88))
  {
    sceNetApctlDelHandler_00476f28(gen_data_004dcc88);
  }
  sceNetApctlTerm_00476f40();
  sceNetInetTerm_00476f58();
  FUN_0032ae2c(gen_arrs32_005650fc);
  return;
}
