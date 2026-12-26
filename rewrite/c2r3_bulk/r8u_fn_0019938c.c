/* GT PSP EBOOT 0x0019938c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_0016c06c(void *, s32, void *);
extern void r8u_call_001990d0(float p0, void * p1);
extern void r8u_call_00199108(float p0, void * p1);

u32 r8u_fn_0019938c(R8uV0019938c_0 * value, u32 value2, void *object3)
{
    r8u_call_0016c06c(value, value2, object3);
    r8u_call_001990d0(value->f_120,value);
    r8u_call_00199108(value->f_120,value);
    return 1;
}