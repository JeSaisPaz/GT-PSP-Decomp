/* GT PSP EBOOT 0x0022e270 - jump thunk to 0x0022e264 */
#include "c1_core.h"

extern u32 ext_0022e264(void);

u32 core_thunks_0022e270(void)
{
    return ext_0022e264();
}
