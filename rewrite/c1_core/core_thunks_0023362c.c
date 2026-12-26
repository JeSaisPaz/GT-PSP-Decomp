/* GT PSP EBOOT 0x0023362c - jump thunk to 0x002335f0 */
#include "c1_core.h"

extern u32 ext_002335f0(void);

u32 core_thunks_0023362c(void)
{
    return ext_002335f0();
}
