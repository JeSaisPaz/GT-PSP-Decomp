/* GT PSP EBOOT 0x0031ACC8 - savedata salt: rolling counter CRC + sceKernelGetSystemTimeLow. */
#include "save.h"

u32 save_time_seed(void)
{
    u32 a = save_time_next(&gt_save_time_state_00564b2c);
    u32 b = sceKernelGetSystemTimeLow();
    return a + b;
}
