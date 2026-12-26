/* GT PSP EBOOT 0x0003d774 - jump thunk to 0x0003d738 */
#include "c1_core.h"

extern u32 ext_0003d738(void);

u32 core_thunks_0003d774(void)
{
    return ext_0003d738();
}
