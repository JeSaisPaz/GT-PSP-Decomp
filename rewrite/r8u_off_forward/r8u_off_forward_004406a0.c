/* GT PSP EBOOT 0x004406a0 - forwards self shifted by -40 to 0x002f6bf4 */
#include "r8u_off_forward.h"

void r8u_off_forward_004406a0(u8 *self, void *object2)
{
    r8u_target_002f6bf4(self - 0x28u, object2);
}
