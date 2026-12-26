/* GT PSP EBOOT 0x0035e038 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_0035e038(void)
{
  u32 result;
  if (gen_u8_0056e1b0 == '\0')
  {
    result = sceKernelCpuSuspendIntr_00476888();
    gen_u8_0056e1b1 = gen_u8_0056e1b1 + '\x01';
    if (gen_u8_0056e1b1 == '\x01')
    {
      sceKernelCpuResumeIntr_004768a8(result);
      FUN_0035e02c();
      gen_u8_0056e1b0 = '\x01';
    }
    else
    {
      sceKernelCpuResumeIntr_004768a8(result);
      if (gen_u8_0056e1b0 == '\0')
      {
        do
        {
          sceKernelDelayThread_00476988(100);
          if (gen_u8_0056e1b0 != '\0')
            break;
          sceKernelDelayThread_00476988(100);
        }
        while (gen_u8_0056e1b0 == '\0');
      }
    }
  }
  if (((s32) gen_data_004dce04) < 0)
  {
    gen_data_004dce04 = 0;
  }
  return;
}
