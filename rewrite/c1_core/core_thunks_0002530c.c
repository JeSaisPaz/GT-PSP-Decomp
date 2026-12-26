/* GT PSP EBOOT 0x0002530c - jump thunk to 0x000252d0 */
#include "c1_core.h"

extern u32 ext_000252d0(void);

u32 core_thunks_0002530c(void)
{
    return ext_000252d0();
}
