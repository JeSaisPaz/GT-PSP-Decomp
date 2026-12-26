/* GT PSP EBOOT 0x001a9f28 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00283eec(void *out_slot, float value);

u32 r8u_fn_001a9f28(void * self)
{
    u32 ptr[4];

    r8u_call_00283eec(ptr, 60.0f);
    if ((void *)self != (void *)ptr) {
        r8u_call_00257ad8(self,ptr[0]);
    }
    return r8u_call_002579ec(ptr);
}