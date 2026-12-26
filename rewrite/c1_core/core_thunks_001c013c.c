/* GT PSP EBOOT 0x001c013c - jump thunk to 0x001c0100 */
#include "c1_core.h"

extern u32 ext_001c0100(void);

u32 core_thunks_001c013c(void)
{
    return ext_001c0100();
}
