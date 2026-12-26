/* GT PSP EBOOT 0x0019d584 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void *r8u_call_001d3d14(u32 p0);
extern void * r8u_call_003f0b68(void);

void *r8u_fn_0019d584(u32 value)
{
    R8uV0019d584_0 * tmp = 0;

    tmp = r8u_call_003f0b68();
    if (tmp->f_14 == 0) {
        return r8u_call_001d3d14(value);
    }
    return tmp;
}