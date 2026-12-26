/* GT PSP EBOOT 0x00448ab4 - forwards self shifted by -160 to 0x0030e5a8 */
#include "r8u_off_forward.h"

u32 r8u_off_forward_00448ab4(u8 *self)
{
    return r8u_target_0030e5a8(self - 0xa0u);
}
