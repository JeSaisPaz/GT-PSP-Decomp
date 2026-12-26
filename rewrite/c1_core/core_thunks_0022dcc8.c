/* GT PSP EBOOT 0x0022dcc8 - jump thunk to 0x0022dcbc */
#include "c1_core.h"

extern u32 ext_0022dcbc(void);

u32 core_thunks_0022dcc8(void)
{
    return ext_0022dcbc();
}
