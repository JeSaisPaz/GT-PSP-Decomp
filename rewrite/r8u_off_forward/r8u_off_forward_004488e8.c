/* GT PSP EBOOT 0x004488e8 - forwards self shifted by -160 to 0x0030e0e0 */
#include "r8u_off_forward.h"

void r8u_off_forward_004488e8(u8 *self)
{
    r8u_target_0030e0e0(self - 0xa0u);
}
