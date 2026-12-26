/* GT PSP EBOOT 0x0023abd8 - jump thunk to 0x0023a998 */
#include "c1_core.h"

extern u32 ext_0023a998(void);

u32 core_thunks_0023abd8(void)
{
    return ext_0023a998();
}
