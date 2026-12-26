/* GT PSP EBOOT 0x001a1450 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern void r8u_call_001a0db8(void * p0);
extern void r8u_call_001a1314(void * p0);
extern void r8u_call_001fe218(void * p0, void *);

void r8u_fn_001a1450(R8uV001a1450_0 * value, void *object2)
{
    u32 tmp = 0;

    r8u_call_001fe218(value, object2);
    r8u_call_001a1314(value);
    tmp = value->f_138;
    if ((tmp & 5) == 0) {
        r8u_call_001a0db8(value);
        tmp = value->f_138;
    }
    value->f_138 = tmp & 0xfffffdff;
    return;
}