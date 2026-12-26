/* GT PSP EBOOT 0x004488d8 - forwards self shifted by -160 to 0x0030dd7c */
#include "r8u_off_forward.h"

u32 r8u_off_forward_004488d8(u8 *self)
{
    return r8u_target_0030dd7c(self - 0xa0u);
}
