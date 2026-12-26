/* GT PSP EBOOT 0x001c66cc - jump thunk to 0x001c66c0 */
#include "c1_core.h"

extern u32 ext_001c66c0(void);

u32 core_thunks_001c66cc(void)
{
    return ext_001c66c0();
}
