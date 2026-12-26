/* GT PSP EBOOT 0x004416d8 - jump thunk to 0x004414d0 */
#include "r8u_thunks.h"

u32 * r8u_thunk_004416d8(void)
{
    return r8u_target_004414d0();
}
