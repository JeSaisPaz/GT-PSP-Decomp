/* GT PSP EBOOT 0x000ad8a8 - jump thunk to 0x000ad888 */
#include "c1_core.h"

extern u32 ext_000ad888(u32);

u32 core_thunks_000ad8a8(u32 value1)
{
    return ext_000ad888(value1);
}
