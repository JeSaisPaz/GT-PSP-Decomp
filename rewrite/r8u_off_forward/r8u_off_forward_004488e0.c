/* GT PSP EBOOT 0x004488e0 - forwards self shifted by -160 to 0x0030ddd8 */
#include "r8u_off_forward.h"

void r8u_off_forward_004488e0(u8 *self)
{
    r8u_target_0030ddd8(self - 0xa0u);
}
