/* GT PSP EBOOT 0x0018e2e8 - jump thunk to 0x0018e2dc */
#include "c1_core.h"

extern u32 ext_0018e2dc(void);

u32 core_thunks_0018e2e8(void)
{
    return ext_0018e2dc();
}
