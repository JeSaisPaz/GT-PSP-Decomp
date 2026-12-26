/* GT PSP EBOOT 0x0042ccc8 - translated from EBOOT decompilation */
#include "r8u_t02.h"

extern u32 r8u_call_002aeaa4(void);

/* returns the word at 0xc, or a default while it is 0 */
u32 r8u_fn_0042ccc8(R8uV0042ccc8_0 *value)
{
    u32 result = value->f_c;
    if (result == 0)
        return r8u_call_002aeaa4();
    return result;
}
