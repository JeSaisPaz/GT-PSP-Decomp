/* GT PSP EBOOT 0x00440b50 - jump thunk to 0x00440a58 */
#include "r8u_thunks.h"

u32 * r8u_thunk_00440b50(void)
{
    return r8u_target_00440a58();
}
