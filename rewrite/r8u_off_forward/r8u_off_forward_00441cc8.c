/* GT PSP EBOOT 0x00441cc8 - forwards self shifted by -40 to 0x002f7ab0 */
#include "r8u_off_forward.h"

void r8u_off_forward_00441cc8(u8 *self, float fvalue2)
{
    r8u_target_002f7ab0(self - 0x28u, fvalue2);
}
