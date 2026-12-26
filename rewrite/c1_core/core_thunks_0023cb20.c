/* GT PSP EBOOT 0x0023cb20 - jump thunk to 0x0023cadc */
#include "c1_core.h"

extern u32 ext_0023cadc(void);

u32 core_thunks_0023cb20(void)
{
    return ext_0023cadc();
}
