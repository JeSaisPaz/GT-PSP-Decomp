/* GT PSP EBOOT 0x00191c78 - jump thunk to 0x00191c6c */
#include "c1_core.h"

extern u32 ext_00191c6c(void);

u32 core_thunks_00191c78(void)
{
    return ext_00191c6c();
}
