/* GT PSP EBOOT 0x00186a8c - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void *r8u_call_00167a38(u32 p0);
extern void * r8u_call_003ec630(void);

void *r8u_fn_00186a8c(u32 value)
{
    R8uV00186a8c_0 * tmp = 0;

    tmp = r8u_call_003ec630();
    if (tmp->f_14 == 0) {
        return r8u_call_00167a38(value);
    }
    return tmp;
}