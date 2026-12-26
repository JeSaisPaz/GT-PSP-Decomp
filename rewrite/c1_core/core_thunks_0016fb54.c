/* GT PSP EBOOT 0x0016fb54 - jump thunk to 0x0016fb48 */
#include "c1_core.h"

extern u32 ext_0016fb48(void);

u32 core_thunks_0016fb54(void)
{
    return ext_0016fb48();
}
