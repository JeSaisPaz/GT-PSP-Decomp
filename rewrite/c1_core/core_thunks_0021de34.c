/* GT PSP EBOOT 0x0021de34 - jump thunk to 0x0021de28 */
#include "c1_core.h"

extern u32 ext_0021de28(void);

u32 core_thunks_0021de34(void)
{
    return ext_0021de28();
}
