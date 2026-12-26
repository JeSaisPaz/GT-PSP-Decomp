/* GT PSP EBOOT 0x00127714 - jump thunk to 0x0031ccac */
#include "c1_core.h"

extern u32 ext_0031ccac(u32);

u32 core_thunks_00127714(u32 value1)
{
    return ext_0031ccac(value1);
}
