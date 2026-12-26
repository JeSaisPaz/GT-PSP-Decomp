/* GT PSP EBOOT 0x00184ee4 - jump thunk to 0x00184ed8 */
#include "c1_core.h"

extern u32 ext_00184ed8(void);

u32 core_thunks_00184ee4(void)
{
    return ext_00184ed8();
}
