/* GT PSP EBOOT 0x004408f8 - jump thunk to 0x00440884 */
#include "r8u_thunks.h"

u32 * r8u_thunk_004408f8(void)
{
    return r8u_target_00440884();
}
