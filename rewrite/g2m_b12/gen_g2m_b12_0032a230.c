/* GT PSP EBOOT 0x0032a230 - leaf helper */
#include "g2m_b12.h"
s32 gen_g2m_b12_0032a230(void)
{
  sceKernelChangeThreadPriority_00476a50(0, 1);
  return sceKernelSleepThreadCB_00476a70();
}
