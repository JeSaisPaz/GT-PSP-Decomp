/* GT PSP EBOOT 0x0022d5fc - jump thunk to 0x0022d5f0 */
#include "c1_core.h"

extern u32 ext_0022d5f0(void);

u32 core_thunks_0022d5fc(void)
{
    return ext_0022d5f0();
}
