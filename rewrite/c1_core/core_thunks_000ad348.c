/* GT PSP EBOOT 0x000ad348 - jump thunk to 0x000ad8a8 */
#include "c1_core.h"

extern u32 ext_000ad8a8(u32);

u32 core_thunks_000ad348(u32 value1)
{
    return ext_000ad8a8(value1);
}
