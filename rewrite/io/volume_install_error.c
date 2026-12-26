/* GT PSP EBOOT 0x0030E124 - [vslot 0xB8] installer result (0 ok, 1 cancelled, 2 failed, 3 see volume_install_status). */
#include "gtvol.h"

u32 volume_install_error(GtVol *vol)
{
    return vol->install_error;
}
