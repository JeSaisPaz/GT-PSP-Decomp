/* GT PSP EBOOT 0x001af410 - jump thunk to 0x001af404 */
#include "c1_core.h"

extern u32 ext_001af404(void);

u32 core_thunks_001af410(void)
{
    return ext_001af404();
}
