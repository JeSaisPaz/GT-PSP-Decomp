/* GT PSP EBOOT 0x002362d8 - jump thunk to 0x002362cc */
#include "c1_core.h"

extern u32 ext_002362cc(void);

u32 core_thunks_002362d8(void)
{
    return ext_002362cc();
}
