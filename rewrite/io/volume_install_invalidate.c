/* GT PSP EBOOT 0x0030E5A8 - [vslot 0xD4] force the next read to re-check the install. */
#include "gtvol.h"

u32 volume_install_invalidate(GtVol *vol)
{
    gt_mutex_lock(&vol->state_lock);
    vol->install_generation = -1;
    gt_mutex_unlock(&vol->state_lock);
    return 1;
}
