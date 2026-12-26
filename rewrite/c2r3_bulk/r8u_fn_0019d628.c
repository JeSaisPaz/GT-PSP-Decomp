/* GT PSP EBOOT 0x0019d628 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void *r8u_call_001d4eb8(u32 p0);
extern void * r8u_call_003f0be8(void);

void *r8u_fn_0019d628(u32 value)
{
    R8uV0019d628_0 * tmp = 0;

    tmp = r8u_call_003f0be8();
    if (tmp->f_14 == 0) {
        return r8u_call_001d4eb8(value);
    }
    return tmp;
}