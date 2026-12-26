/* GT PSP EBOOT 0x000e0160 - jump thunk to 0x00305790 */
#include "c1_core.h"

extern u32 ext_00305790(void);

u32 core_thunks_000e0160(void)
{
    return ext_00305790();
}
