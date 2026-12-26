/* GT PSP EBOOT 0x00196794 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void *r8u_call_0020a050(u32 p0);
extern void * r8u_call_003ef384(void);

void *r8u_fn_00196794(u32 value)
{
    R8uV00196794_0 * tmp = 0;

    tmp = r8u_call_003ef384();
    if (tmp->f_14 == 0) {
        return r8u_call_0020a050(value);
    }
    return tmp;
}