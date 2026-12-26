/* GT PSP EBOOT 0x0030DD7C - [vslot 0x00] destructor. */
#include "gtvol.h"

u32 volume_dtor(GtVol *vol)
{
    GT_STORE_P(vol->vtbl , gtvol_vtable_004d3d60);
    GT_STORE_P(vol->worker.vtbl , gtvol_worker_vtable_004d3e40);
    gt_pool_destroy(&vol->page_pool);
    gt_mutex_destroy(&vol->state_lock);
    gt_mutex_destroy(&vol->read_lock);
    gt_worker_dtor(&vol->worker);
    return gt_fs_dtor(vol);
}
