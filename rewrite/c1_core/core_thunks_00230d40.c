/* GT PSP EBOOT 0x00230d40 - jump thunk to 0x00230d34 */
#include "c1_core.h"

extern u32 ext_00230d34(void);

u32 core_thunks_00230d40(void)
{
    return ext_00230d34();
}
