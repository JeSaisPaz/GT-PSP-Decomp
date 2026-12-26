/* GT PSP EBOOT 0x0018bf88 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void *r8u_call_001919d4(u32 p0);
extern void * r8u_call_003ec8a8(void);

void *r8u_fn_0018bf88(u32 value)
{
    R8uV0018bf88_0 * tmp = 0;

    tmp = r8u_call_003ec8a8();
    if (tmp->f_14 == 0) {
        return r8u_call_001919d4(value);
    }
    return tmp;
}