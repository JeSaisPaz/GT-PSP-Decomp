/* GT PSP EBOOT 0x00448ad4 - forwards self shifted by -160 to 0x00310708 */
#include "r8u_off_forward.h"

u32 r8u_off_forward_00448ad4(u8 *self)
{
    return r8u_target_00310708(self - 0xa0u);
}
