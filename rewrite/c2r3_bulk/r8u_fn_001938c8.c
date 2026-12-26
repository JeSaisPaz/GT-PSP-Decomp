/* GT PSP EBOOT 0x001938c8 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void *r8u_call_001fe7c8(u32 p0);
extern void * r8u_call_003ed9d4(void);

void *r8u_fn_001938c8(u32 value)
{
    R8uV001938c8_0 * tmp = 0;

    tmp = r8u_call_003ed9d4();
    if (tmp->f_14 == 0) {
        return r8u_call_001fe7c8(value);
    }
    return tmp;
}