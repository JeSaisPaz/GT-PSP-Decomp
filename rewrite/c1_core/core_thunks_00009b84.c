/* GT PSP EBOOT 0x00009b84 - jump thunk to 0x00009b48 */
#include "c1_core.h"

extern u32 ext_00009b48(void);

u32 core_thunks_00009b84(void)
{
    return ext_00009b48();
}
