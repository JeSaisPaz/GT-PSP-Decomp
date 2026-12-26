/* GT PSP EBOOT 0x001ba7fc - jump thunk to 0x001ba7f0 */
#include "c1_core.h"

extern u32 ext_001ba7f0(void);

u32 core_thunks_001ba7fc(void)
{
    return ext_001ba7f0();
}
