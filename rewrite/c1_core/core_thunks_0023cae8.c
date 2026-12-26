/* GT PSP EBOOT 0x0023cae8 - jump thunk to 0x0023cad0 */
#include "c1_core.h"

extern u32 ext_0023cad0(void);

u32 core_thunks_0023cae8(void)
{
    return ext_0023cad0();
}
