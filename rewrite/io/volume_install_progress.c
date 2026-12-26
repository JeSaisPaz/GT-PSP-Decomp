/* GT PSP EBOOT 0x0030E174 - [vslot 0xCC] bytes copied so far by the installer. */
#include "gtvol.h"

u32 volume_install_progress(GtVol *vol)
{
    return vol->install_done;
}
