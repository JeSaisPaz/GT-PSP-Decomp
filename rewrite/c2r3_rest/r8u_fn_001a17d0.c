/* GT PSP EBOOT 0x001a17d0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a0db8(void * p0);
extern void r8u_call_001a1314(void * p0);
extern void r8u_call_001a16e0(void * p0);
extern void r8u_call_001b659c(void * p0);
extern u32 r8u_call_00277db0(void * p0);
extern u32 r8u_call_00331f60(u32 p0);
extern void * r8u_call_003864c0(void * p0, u32 p1, u32 p2);

void r8u_fn_001a17d0(R8uV001a17d0_0 * value)
{
    u32 tmp = 0;
    u32 tmp2 = 0;

    r8u_call_001b659c(value);
    tmp = r8u_call_00277db0(value);
    tmp2 = r8u_call_00331f60(tmp);
    r8u_call_003864c0((void *)(((u8 *)value)+ 0x130),tmp,tmp2);
    r8u_call_001a16e0(value);
    r8u_call_001a1314(value);
    if (((value->f_138) & 5) == 1) {
        r8u_call_001a0db8(value);
        return;
    }
    return;
}