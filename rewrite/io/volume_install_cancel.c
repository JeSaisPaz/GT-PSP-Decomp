/* GT PSP EBOOT 0x0030E118 - [vslot 0xB4] ask the running installer to stop. */
#include "gtvol.h"

void volume_install_cancel(GtVol *vol)
{
    vol->install_cancel = 1;
}
