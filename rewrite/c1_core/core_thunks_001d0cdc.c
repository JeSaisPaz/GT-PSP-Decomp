/* GT PSP EBOOT 0x001d0cdc - jump thunk to 0x001d0ca0 */
#include "c1_core.h"

extern u32 ext_001d0ca0(void);

u32 core_thunks_001d0cdc(void)
{
    return ext_001d0ca0();
}
