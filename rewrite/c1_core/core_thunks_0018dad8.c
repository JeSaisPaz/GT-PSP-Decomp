/* GT PSP EBOOT 0x0018dad8 - jump thunk to 0x0018dacc */
#include "c1_core.h"

extern u32 ext_0018dacc(void);

u32 core_thunks_0018dad8(void)
{
    return ext_0018dacc();
}
