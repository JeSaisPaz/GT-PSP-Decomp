/* GT PSP EBOOT 0x002e76ec - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_002e76ec(void)
{
  if (gen_data_0053e038 == 0)
  {
    gen_data_0053e03c = sceKernelCpuSuspendIntr_00476888();
  }
  gen_data_0053e038 = gen_data_0053e038 + 1;
  return;
}
