/* GT PSP EBOOT 0x002180bc - jump thunk to 0x002180b0 */
#include "c1_core.h"

extern u32 ext_002180b0(void);

u32 core_thunks_002180bc(void)
{
    return ext_002180b0();
}
