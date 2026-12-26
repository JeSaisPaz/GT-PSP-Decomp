/* GT PSP EBOOT 0x0030EC14 - [vslot 0x0C] unmount: close GT.VOL, free the ToC/hash/bitmap buffers. */
#include "gtvol.h"

void volume_close(GtVol *vol)
{
    gt_io_close(vol->vol_fd);
    gt_free(GT_LOAD_P(u8, vol->hash_block));
    gt_free(GT_LOAD_P(u16, vol->page_bounds));
    gt_free(GT_LOAD_P(void, vol->pool_memory));
    gt_free_raw(GT_LOAD_P(u8, vol->chunk_checked));
    gt_free_raw(GT_LOAD_P(u8, vol->chunk_valid));
    gt_free(GT_LOAD_P(u8, vol->chunk_buffer));
    gt_umd_release();
    vol->install_marker = -1;
    vol->page_count = 0;
    vol->vol_fd = -1;
    vol->hash_block_cached = -1;
    GT_STORE_P(vol->page_bounds , 0);
    GT_STORE_P(vol->pool_memory , 0);
    vol->install_valid = 0;
    vol->install_generation = -1;
    vol->bitmap_bytes = 0;
    GT_STORE_P(vol->chunk_checked , 0);
    GT_STORE_P(vol->chunk_valid , 0);
    GT_STORE_P(vol->locked_page , 0);
}
