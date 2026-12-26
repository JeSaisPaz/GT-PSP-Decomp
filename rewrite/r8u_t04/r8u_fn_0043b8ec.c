/* GT PSP EBOOT 0x0043b8ec - translated from EBOOT decompilation */
#include "r8u_t04.h"

extern void r8u_call_00331254(u32 p0);
extern void r8u_call_00360654(void * p0);
extern void r8u_call_0043b8bc(u32 p0, u32 p1, void * p2);

void r8u_fn_0043b8ec(u32 value, R8uV0043b8ec_0 * value2)
{
    u8 ptr[16];

    (void)value;

    if (value2 != 0) {
        r8u_call_0043b8bc(value2->f_40,value2->f_44,ptr);
        if (value2->f_40 != 0) {
            r8u_call_00331254(value2->f_40);
        }
        r8u_call_00360654(value2);
    }
    return;
}