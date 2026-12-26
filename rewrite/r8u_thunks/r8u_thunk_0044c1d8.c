/* GT PSP EBOOT 0x0044c1d8 - jump thunk to 0x0044c034 */
#include "r8u_thunks.h"

void r8u_thunk_0044c1d8(u32 first, u32 second, u32 third, R8uCallback fourth)
{
    r8u_target_0044c034(first, second, third, fourth);
}
