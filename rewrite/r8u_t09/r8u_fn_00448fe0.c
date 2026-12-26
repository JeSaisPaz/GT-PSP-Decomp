/* GT PSP EBOOT 0x00448fe0 - translated from EBOOT decompilation */
#include "r8u_t09.h"

extern u32 r8u_call_0036041c(void * p0);
extern void r8u_call_00360494(void * p0);
extern u32 r8u_scalar_00573380;
extern u32 r8u_scalar_00573384;
extern u32 r8u_scalar_00573388;
extern u8 r8u_data_00573378[];
extern u8 r8u_data_00573380[];
extern u8 r8u_scalar_00573378;

void * r8u_fn_00448fe0(void)
{
    s32 tmp;

    if ((r8u_scalar_00573378 == '\0') && (tmp = r8u_call_0036041c(r8u_data_00573378), tmp != 0)) {
        r8u_scalar_00573388 = 0;
        r8u_scalar_00573384 = 0;
        r8u_scalar_00573380 = 0;
        r8u_call_00360494(r8u_data_00573378);
    }
    return r8u_data_00573380;
}