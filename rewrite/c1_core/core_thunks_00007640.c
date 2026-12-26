/* GT PSP EBOOT 0x00007640 - jump thunk to 0x000075cc */
#include "c1_core.h"

extern u32 ext_000075cc(void);

u32 core_thunks_00007640(void)
{
    return ext_000075cc();
}
