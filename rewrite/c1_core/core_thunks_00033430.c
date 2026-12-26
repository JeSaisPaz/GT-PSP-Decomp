/* GT PSP EBOOT 0x00033430 - jump thunk to 0x000333f4 */
#include "c1_core.h"

extern u32 ext_000333f4(void);

u32 core_thunks_00033430(void)
{
    return ext_000333f4();
}
