/* GT PSP EBOOT 0x002396d8 - jump thunk to 0x002396cc */
#include "c1_core.h"

extern u32 ext_002396cc(void);

u32 core_thunks_002396d8(void)
{
    return ext_002396cc();
}
