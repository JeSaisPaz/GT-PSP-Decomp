/* GT PSP EBOOT 0x0023ad6c - jump thunk to 0x0023a9a4 */
#include "c1_core.h"

extern u32 ext_0023a9a4(void);

u32 core_thunks_0023ad6c(void)
{
    return ext_0023a9a4();
}
