/* GT PSP EBOOT 0x0019c6d8 - jump thunk to 0x0019c6cc */
#include "c1_core.h"

extern u32 ext_0019c6cc(void);

u32 core_thunks_0019c6d8(void)
{
    return ext_0019c6cc();
}
