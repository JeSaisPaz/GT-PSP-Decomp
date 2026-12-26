/* GT PSP EBOOT 0x0030F388 - [vslot 0x08] mount: wait for the UMD, open GT.VOL (retrying behind the
 * disc-error screen), decode the header, load the page-boundary table and set up the page cache
 * and install bitmaps.  An unknown magic leaves the volume unopened, silently. */
#include "gtvol.h"

void volume_open(GtVol *vol)
{
    GtPathBuf path;
    GtIoStat st;
    GtPoolArena arena;
    u32 header[16] __attribute__((aligned(64)));
    u32 bounds_len;

    gt_umd_wait(vol->vol_path);
    GT_STORE_P(path.buf , vol->install_path);
    vol->install_path[0] = '\0';
    path.cap = sizeof vol->install_path;
    path.len = 0;
    gt_path_append(volume_install_dir(&path), "CONTENTS.DAT");
    for (;;) {
        if (sceIoGetstat(vol->vol_path, &st) == 0) {
            vol->disc_lbn = st.private_data[0];
            vol->vol_fd = gt_io_open(vol->vol_path, PSP_O_RDONLY, 0);
            if (vol->vol_fd >= 0)
                break;
        }
        gt_disc_error_wait();
    }

    volume_read_raw(vol, 0, header, sizeof header);
    if (header[0] != GT_VOL_MAGIC && header[0] != GT_VOL_MAGIC_PACKED)
        return;
    volume_decrypt_table((u8 *)&header[1], (const u8 *)&header[1], 4);
    volume_decrypt_table((u8 *)&header[2], (const u8 *)&header[2], 8);
    volume_decrypt_table((u8 *)&header[4], (const u8 *)&header[4], 4);
    volume_decrypt_table((u8 *)&header[5], (const u8 *)&header[5], 4);
    volume_decrypt_table((u8 *)&header[6], (const u8 *)&header[6], 4);
    volume_decrypt_table((u8 *)&header[7], (const u8 *)&header[7], 4);
    volume_decrypt_table((u8 *)&header[8], (const u8 *)&header[8], 4);
    vol->magic = header[0];
    vol->header_04 = header[1];
    vol->serial_lo = header[2];
    vol->serial_hi = header[3];
    vol->toc_block = header[4];
    vol->data_block = header[5];
    vol->bound_count = header[6];
    vol->toc_length = header[7];
    vol->data_chunks = header[8];
    vol->header_24 = header[9]; /* not decoded */

    vol->hash_first_block = 1;
    vol->block_size = GT_VOL_BLOCK;
    vol->hash_block_cached = -1;
    GT_STORE_P(vol->hash_block , gt_alloc(GT_VOL_BLOCK, 1));
    vol->toc_block_index = vol->hash_first_block + vol->toc_block;
    vol->toc_offset = vol->toc_block_index * GT_VOL_BLOCK;
    if (vol->magic == GT_VOL_MAGIC_PACKED) {
        /* whole ToC in memory; bounds are u32 */
        GT_STORE_P(vol->page_bounds , gt_alloc(vol->toc_length, 1));
        volume_read_raw(vol, vol->toc_offset, GT_LOAD_P(u16, vol->page_bounds), vol->toc_length);
        vol->io_unit = 0x2800;
        bounds_len = vol->bound_count * 4 + 4;
    } else {
        /* bound_count + 1 u16 boundaries (one more than the format note's table) */
        bounds_len = vol->bound_count * 2 + 2;
        GT_STORE_P(vol->page_bounds , gt_alloc(bounds_len, 1));
        volume_read_raw(vol, vol->toc_offset, GT_LOAD_P(u16, vol->page_bounds), bounds_len);
    }
    volume_decrypt_table((u8 *)GT_LOAD_P(u16, vol->page_bounds), (const u8 *)GT_LOAD_P(u16, vol->page_bounds), bounds_len);

    GT_STORE_P(vol->pool_memory , gt_alloc(GT_VOL_PAGE_POOL, 1));
    GT_STORE_P(arena.base , GT_LOAD_P(void, vol->pool_memory));
    arena.size = GT_VOL_PAGE_POOL;
    gt_pool_setup(&vol->page_pool, &arena);

    vol->install_marker = -1;
    vol->data_block_index = vol->toc_block_index + vol->data_block;
    vol->install_generation = -1;
    vol->bitmap_bytes = (vol->data_chunks + 7) >> 3;
    vol->data_offset = vol->data_block_index * GT_VOL_BLOCK;
    GT_STORE_P(vol->locked_page , 0);
    vol->page_count = 0;
    vol->install_valid = 0;
    GT_STORE_P(vol->chunk_checked , gt_malloc(vol->bitmap_bytes));
    GT_STORE_P(vol->chunk_valid , gt_malloc(vol->bitmap_bytes));
    GT_STORE_P(vol->chunk_buffer , gt_alloc(GT_VOL_BLOCK, 1));
    volume_clear_chunk_bitmaps(vol);
}
