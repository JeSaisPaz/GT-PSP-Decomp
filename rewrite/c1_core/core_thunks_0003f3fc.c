/* GT PSP EBOOT 0x0003f3fc - jump thunk to 0x0003f3c0 */
#include "c1_core.h"

extern u32 ext_0003f3c0(void);

u32 core_thunks_0003f3fc(void)
{
    return ext_0003f3c0();
}
