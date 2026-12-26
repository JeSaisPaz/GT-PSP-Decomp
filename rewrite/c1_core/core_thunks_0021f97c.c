/* GT PSP EBOOT 0x0021f97c - jump thunk to 0x0021f79c */
#include "c1_core.h"

extern u32 ext_0021f79c(void);

u32 core_thunks_0021f97c(void)
{
    return ext_0021f79c();
}
