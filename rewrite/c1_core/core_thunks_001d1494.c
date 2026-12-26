/* GT PSP EBOOT 0x001d1494 - jump thunk to 0x001d1458 */
#include "c1_core.h"

extern u32 ext_001d1458(void);

u32 core_thunks_001d1494(void)
{
    return ext_001d1458();
}
