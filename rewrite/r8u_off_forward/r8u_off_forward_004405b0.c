/* GT PSP EBOOT 0x004405b0 - forwards self shifted by -212 to 0x002f6974 */
#include "r8u_off_forward.h"

void r8u_off_forward_004405b0(u8 *self, void *object2)
{
    r8u_target_002f6974(self - 0xd4u, object2);
}
