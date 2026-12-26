/* GT PSP EBOOT 0x0019a1a8 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void *r8u_call_0020a050(u32 p0);
extern void * r8u_call_003f0318(void);

void *r8u_fn_0019a1a8(u32 value)
{
    R8uV0019a1a8_0 * tmp = 0;

    tmp = r8u_call_003f0318();
    if (tmp->f_14 == 0) {
        return r8u_call_0020a050(value);
    }
    return tmp;
}