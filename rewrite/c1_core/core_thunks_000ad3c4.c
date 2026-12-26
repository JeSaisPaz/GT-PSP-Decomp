/* GT PSP EBOOT 0x000ad3c4 - jump thunk to 0x000ad8b8 */
#include "c1_core.h"

extern u32 ext_000ad8b8(void);

u32 core_thunks_000ad3c4(void)
{
    return ext_000ad8b8();
}
