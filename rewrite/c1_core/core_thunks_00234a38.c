/* GT PSP EBOOT 0x00234a38 - jump thunk to 0x00234a2c */
#include "c1_core.h"

extern u32 ext_00234a2c(void);

u32 core_thunks_00234a38(void)
{
    return ext_00234a2c();
}
