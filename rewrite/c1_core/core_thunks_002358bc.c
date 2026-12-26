/* GT PSP EBOOT 0x002358bc - jump thunk to 0x002358b0 */
#include "c1_core.h"

extern u32 ext_002358b0(void);

u32 core_thunks_002358bc(void)
{
    return ext_002358b0();
}
