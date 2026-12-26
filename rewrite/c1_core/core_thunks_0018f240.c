/* GT PSP EBOOT 0x0018f240 - jump thunk to 0x0018f234 */
#include "c1_core.h"

extern u32 ext_0018f234(void);

u32 core_thunks_0018f240(void)
{
    return ext_0018f234();
}
