/* GT PSP EBOOT 0x000310ac - jump thunk to 0x000310a0 */
#include "c1_core.h"

extern u32 ext_000310a0(void);

u32 core_thunks_000310ac(void)
{
    return ext_000310a0();
}
