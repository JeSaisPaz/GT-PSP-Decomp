/* GT PSP EBOOT 0x0018981c - jump thunk to 0x00189810 */
#include "c1_core.h"

extern u32 ext_00189810(void);

u32 core_thunks_0018981c(void)
{
    return ext_00189810();
}
