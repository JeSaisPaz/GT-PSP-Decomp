/* GT PSP EBOOT 0x0018d5fc - jump thunk to 0x0018d5f0 */
#include "c1_core.h"

extern u32 ext_0018d5f0(void);

u32 core_thunks_0018d5fc(void)
{
    return ext_0018d5f0();
}
