/* GT PSP EBOOT 0x0030E108 - [vslot 0xB0] clear installer progress, error and cancel request. */
#include "gtvol.h"

void volume_install_reset(GtVol *vol)
{
    vol->install_cancel = 0;
    vol->install_done = 0;
    vol->install_error = 0;
}
