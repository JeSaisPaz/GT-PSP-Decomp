/* GT PSP EBOOT 0x00190f9c - jump thunk to 0x00190f90 */
#include "c1_core.h"

extern u32 ext_00190f90(void);

u32 core_thunks_00190f9c(void)
{
    return ext_00190f90();
}
