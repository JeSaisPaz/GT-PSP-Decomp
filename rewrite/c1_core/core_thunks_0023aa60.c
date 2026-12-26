/* GT PSP EBOOT 0x0023aa60 - jump thunk to 0x0023a980 */
#include "c1_core.h"

extern u32 ext_0023a980(void);

u32 core_thunks_0023aa60(void)
{
    return ext_0023a980();
}
