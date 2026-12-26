/* GT PSP EBOOT 0x00310708 - [vslot 0xBC] volume_install_verify (result passed through). */
#include "gtvol.h"

u32 volume_install_check(GtVol *vol)
{
    volatile u32 r = volume_install_verify(vol);
    return r;
}
