/* GT PSP EBOOT 0x000fc0bc - jump thunk to 0x0010a75c */
#include "c1_core.h"

extern u32 ext_0010a75c(u32, u32);

u32 core_thunks_000fc0bc(u32 value1, u32 value2)
{
    return ext_0010a75c(value1, value2);
}
