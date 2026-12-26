/* GT PSP EBOOT 0x00440e58 - jump thunk to 0x00440cd8 */
#include "r8u_thunks.h"

u32 * r8u_thunk_00440e58(void)
{
    return r8u_target_00440cd8();
}
