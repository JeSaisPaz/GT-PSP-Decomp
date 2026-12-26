/* GT PSP EBOOT 0x000a2c78 - jump thunk to 0x000a2c70 */
#include "c1_core.h"

extern u32 ext_000a2c70(void);

u32 core_thunks_000a2c78(void)
{
    return ext_000a2c70();
}
