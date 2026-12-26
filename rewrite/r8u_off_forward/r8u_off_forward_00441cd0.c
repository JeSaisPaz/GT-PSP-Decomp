/* GT PSP EBOOT 0x00441cd0 - forwards self shifted by -40 to 0x002f7afc */
#include "r8u_off_forward.h"

void r8u_off_forward_00441cd0(u8 *self)
{
    r8u_target_002f7afc(self - 0x28u);
}
