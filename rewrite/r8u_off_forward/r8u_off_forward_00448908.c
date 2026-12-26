/* GT PSP EBOOT 0x00448908 - forwards self shifted by -160 to 0x0030e12c */
#include "r8u_off_forward.h"

s32 r8u_off_forward_00448908(u8 *self)
{
    return (u32) r8u_target_0030e12c(self - 0xa0u);
}
