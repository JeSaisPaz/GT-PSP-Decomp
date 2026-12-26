/* GT PSP EBOOT 0x002e7734 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_002e7734(void)
{
  gen_data_0053e038 = gen_data_0053e038 + (-1);
  if (gen_data_0053e038 == 0)
  {
    sceKernelCpuResumeIntr_004768a8(gen_data_0053e03c);
  }
  return;
}
