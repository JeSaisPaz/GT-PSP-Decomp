/* GT PSP EBOOT 0x00438b2c - translated from EBOOT decompilation */
#include "r8u_t03.h"

extern void r8u_call_002becdc(u32 p0);
extern void r8u_call_00360654(u32 p0);
extern void sceKernelDeleteLwMutex(u32 p0);

void r8u_fn_00438b2c(u32 value, s32 value2)
{
    (void)value;

    if (value2 == 0) {
        return;
    }
    sceKernelDeleteLwMutex(value2 + 0xb68);
    r8u_call_002becdc(value2 + 0x9dc);
    r8u_call_00360654(value2);
    return;
}