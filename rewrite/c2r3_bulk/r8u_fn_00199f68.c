/* GT PSP EBOOT 0x00199f68 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"

extern u32 r8u_call_00199000(void);
extern void r8u_call_00257ad8(u32 p0, u32 p1);
extern u32 r8u_call_00272f20(u32 p0, u32 p1);

u32 r8u_fn_00199f68(u32 value, R8uV00199f68_0 * other)
{
    u32 tmp = 0;
    s32 tmp2 = 0;

    tmp2 = other->f_0;
    if (tmp2 != 0) {
        tmp = r8u_call_00199000();
        tmp2 = r8u_call_00272f20(tmp2,tmp);
        if (tmp2 != 0) {
            r8u_call_00257ad8(value,other->f_0);
            return 1;
        }
    }
    return 0;
}