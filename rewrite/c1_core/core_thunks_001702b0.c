/* GT PSP EBOOT 0x001702b0 - jump thunk to 0x001702a4 */
#include "c1_core.h"

extern u32 ext_001702a4(void);

u32 core_thunks_001702b0(void)
{
    return ext_001702a4();
}
