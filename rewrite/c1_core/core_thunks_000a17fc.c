/* GT PSP EBOOT 0x000a17fc - jump thunk to 0x000a1740 */
#include "c1_core.h"

extern u32 ext_000a1740(void);

u32 core_thunks_000a17fc(void)
{
    return ext_000a1740();
}
