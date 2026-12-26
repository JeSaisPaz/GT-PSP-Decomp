/* GT PSP EBOOT 0x0023fc9c - jump thunk to 0x0023fc90 */
#include "c1_core.h"

extern u32 ext_0023fc90(void);

u32 core_thunks_0023fc9c(void)
{
    return ext_0023fc90();
}
