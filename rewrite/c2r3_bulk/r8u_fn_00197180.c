/* GT PSP EBOOT 0x00197180 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void *r8u_call_001fe7c8(u32 p0);
extern void * r8u_call_003ef7c0(void);

void *r8u_fn_00197180(u32 value)
{
    R8uV00197180_0 * tmp = 0;

    tmp = r8u_call_003ef7c0();
    if (tmp->f_14 == 0) {
        return r8u_call_001fe7c8(value);
    }
    return tmp;
}