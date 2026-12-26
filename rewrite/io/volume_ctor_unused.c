/* GT PSP EBOOT 0x0030DAC0 - byte-identical twin of volume_ctor (GCC emits both constructor variants); no caller. */
#include "gtvol.h"

void *volume_ctor_unused(GtVol *vol, const char *vol_path, const char *mount_name, u32 limit)
{
    gt_fs_ctor(vol);
    gt_worker_ctor(&vol->worker);
    GT_STORE_P(vol->vtbl , gtvol_vtable_004d3d60);
    GT_STORE_P(vol->worker.vtbl , gtvol_worker_vtable_004d3e40);
    GT_STORE_P(vol->mount_name , mount_name);
    vol->vol_fd = -1;
    vol->disc_lbn = 0;
    gt_mutex_init(&vol->read_lock);
    gt_mutex_init(&vol->state_lock);
    vol->install_marker = -1;
    vol->hash_block_cached = -1;
    vol->install_generation = -1;
    vol->hash_first_block = 0;
    vol->block_size = 0;
    GT_STORE_P(vol->hash_block , 0);
    vol->toc_block_index = 0;
    vol->toc_offset = 0;
    GT_STORE_P(vol->page_bounds , 0);
    GT_STORE_P(vol->pool_memory , 0);
    vol->data_block_index = 0;
    vol->data_offset = 0;
    vol->install_valid = 0;
    vol->bitmap_bytes = 0;
    GT_STORE_P(vol->chunk_checked , 0);
    GT_STORE_P(vol->chunk_valid , 0);
    GT_STORE_P(vol->chunk_buffer , 0);
    vol->install_done = 0;
    vol->install_error = 0;
    vol->install_cancel = 0;
    gt_pool_init(&vol->page_pool);
    GT_STORE_P(vol->locked_page , 0);
    vol->page_count = 0;
    gt_module_init(vol->support_module, "libsuppreacc.prx");
    vol->limit = limit;
    gt_strncpy(vol->vol_path, vol_path, sizeof vol->vol_path);
    gt_memset(vol->install_path, 0, sizeof vol->install_path);
    return gt_memset(vol->pages, 0, sizeof vol->pages);
}
