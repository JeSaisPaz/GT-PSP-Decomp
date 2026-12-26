/* GT PSP EBOOT 0x0044e01c - translated from EBOOT decompilation */
#include "r8u_t10.h"

extern void r8u_call_00331254(void * p0);
extern void r8u_call_00358094(void * p0);
extern void r8u_call_00360654(u32 p0);

u32 r8u_fn_0044e01c(u32 value, R8uV0044e01c_0 * other)
{
    u32 tmp;

    (void)value;

    tmp = other->f_0;
    r8u_call_00358094(other);
    if (other->f_14 != 0) {
        r8u_call_00360654(other->f_14);
    }
    r8u_call_00331254(other);
    return tmp;
}