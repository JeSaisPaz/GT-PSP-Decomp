/* GT PSP EBOOT 0x0004062c - jump thunk to 0x000405f0 */
#include "c1_core.h"

extern u32 ext_000405f0(void);

u32 core_thunks_0004062c(void)
{
    return ext_000405f0();
}
