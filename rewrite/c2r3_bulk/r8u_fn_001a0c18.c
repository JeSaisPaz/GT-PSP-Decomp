/* GT PSP EBOOT 0x001a0c18 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern void *r8u_call_0020a050(u32 p0);
extern void * r8u_call_003f2dc0(void);

void *r8u_fn_001a0c18(u32 value)
{
    R8uV001a0c18_0 * tmp = 0;

    tmp = r8u_call_003f2dc0();
    if (tmp->f_14 == 0) {
        return r8u_call_0020a050(value);
    }
    return tmp;
}