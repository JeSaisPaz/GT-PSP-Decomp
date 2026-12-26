/* GT PSP EBOOT 0x00005b28 - jump thunk to 0x00005aec */
#include "c1_core.h"

extern u32 ext_00005aec(void);

u32 core_thunks_00005b28(void)
{
    return ext_00005aec();
}
