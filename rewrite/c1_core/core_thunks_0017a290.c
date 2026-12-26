/* GT PSP EBOOT 0x0017a290 - jump thunk to 0x0017a284 */
#include "c1_core.h"

extern u32 ext_0017a284(void);

u32 core_thunks_0017a290(void)
{
    return ext_0017a284();
}
