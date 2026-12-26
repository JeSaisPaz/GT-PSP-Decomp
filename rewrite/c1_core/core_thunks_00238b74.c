/* GT PSP EBOOT 0x00238b74 - jump thunk to 0x00238b38 */
#include "c1_core.h"

extern u32 ext_00238b38(void);

u32 core_thunks_00238b74(void)
{
    return ext_00238b38();
}
