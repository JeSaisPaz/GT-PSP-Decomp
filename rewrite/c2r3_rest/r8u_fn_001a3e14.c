/* GT PSP EBOOT 0x001a3e14 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001a2ea4(u32 p0);
extern u32 r8u_call_001a317c(u32 p0);
extern void r8u_call_001a3c80(u32 p0, u32 p1);
extern void r8u_call_00316844(void);
extern u32 r8u_call_003559e0(u32 p0);

void r8u_fn_001a3e14(u32 value, u32 value2)
{
    s32 tmp = 0;

    tmp = r8u_call_001a317c(value);
    if (tmp != 0) {
        r8u_call_001a3c80(value,value2);
        while (tmp = r8u_call_001a2ea4(value), tmp == 2) {
            r8u_call_00316844();
            r8u_call_003559e0(1);
        }
    }
    return;
}