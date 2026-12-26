/* GT PSP EBOOT 0x00172cdc - jump thunk to 0x00172cd0 */
#include "c1_core.h"

extern u32 ext_00172cd0(void);

u32 core_thunks_00172cdc(void)
{
    return ext_00172cd0();
}
