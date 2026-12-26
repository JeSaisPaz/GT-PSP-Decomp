/* GT PSP EBOOT 0x0019e4f0 - jump thunk to 0x0019e4e4 */
#include "c1_core.h"

extern u32 ext_0019e4e4(void);

u32 core_thunks_0019e4f0(void)
{
    return ext_0019e4e4();
}
