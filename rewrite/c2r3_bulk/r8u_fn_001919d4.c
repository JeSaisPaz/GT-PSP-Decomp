/* GT PSP EBOOT 0x001919d4 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void *r8u_call_001fe7c8(u32 p0);
extern void * r8u_call_003eca98(void);

void *r8u_fn_001919d4(u32 value)
{
    R8uV001919d4_0 * tmp = 0;

    tmp = r8u_call_003eca98();
    if (tmp->f_14 == 0) {
        return r8u_call_001fe7c8(value);
    }
    return tmp;
}