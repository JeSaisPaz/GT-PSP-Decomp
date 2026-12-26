/* GT PSP EBOOT 0x001c88d4 - jump thunk to 0x001c8898 */
#include "c1_core.h"

extern u32 ext_001c8898(void);

u32 core_thunks_001c88d4(void)
{
    return ext_001c8898();
}
