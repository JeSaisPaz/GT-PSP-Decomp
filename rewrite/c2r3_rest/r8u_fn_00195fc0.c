/* GT PSP EBOOT 0x00195fc0 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern float r8u_call_001956b8(u32 p0);
extern void r8u_call_00195ad4(void * p0, void * p1);
extern void r8u_call_002579ec(void * p0);
extern void r8u_call_00257ad8(void * p0, u32 p1);
extern void r8u_call_00257b7c(void * p0);
extern void r8u_call_00283eec(void *out_slot, float value);
extern u8 r8u_data_004a0598[];

void r8u_fn_00195fc0(u32 * self, u8 * other)
{
    float tmp = 0.0f;
    s32 tmp2 = 0;
    u32 ptr[3];

    r8u_call_00195ad4(&tmp2, other);
    if (tmp2 == 0) {
        r8u_call_00257b7c(r8u_data_004a0598);
    }
    tmp = r8u_call_001956b8(tmp2);
    r8u_call_00283eec(ptr, tmp);
    if (self != (void *)ptr) {
        r8u_call_00257ad8(self,ptr[0]);
    }
    r8u_call_002579ec(ptr);
    r8u_call_002579ec(&tmp2);
    return;
}