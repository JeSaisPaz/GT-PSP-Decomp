/* GT PSP EBOOT 0x00009668 - jump thunk to 0x0000962c */
#include "c1_core.h"

extern u32 ext_0000962c(void);

u32 core_thunks_00009668(void)
{
    return ext_0000962c();
}
