/* GT PSP EBOOT 0x00438040 - jump thunk to 0x0031bd24 */
#include "r8u_thunks.h"

void r8u_thunk_00438040(u32 * first, u32 second)
{
    r8u_target_0031bd24(first, second);
}
