/* GT PSP EBOOT 0x001796cc - jump thunk to 0x001796c0 */
#include "c1_core.h"

extern u32 ext_001796c0(void);

u32 core_thunks_001796cc(void)
{
    return ext_001796c0();
}
