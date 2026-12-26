/* GT PSP EBOOT 0x0042c43c - translated from EBOOT decompilation */
#include "r8u_t01.h"

extern u32 r8u_call_002b0a44(void);

/* returns the word at 0xc, or a default while it is 0 */
u32 r8u_fn_0042c43c(R8uV0042c43c_0 *value)
{
    u32 result = value->f_c;
    if (result == 0)
        return r8u_call_002b0a44();
    return result;
}
