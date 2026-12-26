/* GT PSP EBOOT 0x00448910 - forwards self shifted by -160 to 0x0030e13c */
#include "r8u_off_forward.h"

u64 r8u_off_forward_00448910(u8 *self)
{
    return r8u_target_0030e13c(self - 0xa0u);
}
