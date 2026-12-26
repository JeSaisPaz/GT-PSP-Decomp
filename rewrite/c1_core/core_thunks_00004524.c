/* GT PSP EBOOT 0x00004524 - jump thunk to 0x00004518 */
#include "c1_core.h"

extern u32 ext_00004518(void);

u32 core_thunks_00004524(void)
{
    return ext_00004518();
}
