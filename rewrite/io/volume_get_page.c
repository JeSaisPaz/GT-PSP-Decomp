/* GT PSP EBOOT 0x0030F7E0 - pointer to ToC page `page` (raw, still S-boxed bytes).
 *
 * Pages live in a 64-slot cache inside a 48 KiB movable arena.  The slot list is kept ordered by
 * (size class, depth); a hit moves forward past slots that sort after it, a miss evicts from the
 * end until the page fits.  Missing pages are read straight from GT.VOL at
 * toc_offset + bounds[page] * 0x40, length (bounds[page + 1] - bounds[page]) * 0x40.  The returned
 * pointer stays valid only until the next call (the previous page is unlocked on entry). */
#include "gtvol.h"

const u8 *volume_get_page(GtVol *vol, u32 page, u8 depth)
{
    GtPool *pool;
    GtVolPageSlot tmp;
    s32 count;
    s32 i;
    s32 j;
    u32 start;
    u32 units;
    u32 bytes;
    GtPoolBlock *handle;
    s32 cls;
    s32 prev_cls;
    s32 cur_cls;
    u32 toc_offset;
    u8 *data;

    pool = &vol->page_pool;
    if (GT_LOAD_P(GtPoolBlock, vol->locked_page) != 0)
        gt_pool_unlock(pool, GT_LOAD_P(GtPoolBlock, vol->locked_page));

    count = vol->page_count;
    for (i = 0; i < count; i++) {
        if (vol->pages[i].page == page)
            break;
    }
    if (i != count) {
        while (i > 0) {
            prev_cls = volume_page_size_class(vol->pages[i - 1].units);
            cur_cls = volume_page_size_class(vol->pages[i].units);
            if (prev_cls < cur_cls)
                break;
            if (prev_cls == cur_cls && vol->pages[i - 1].depth < vol->pages[i].depth)
                break;
            tmp = vol->pages[i];
            vol->pages[i] = vol->pages[i - 1];
            vol->pages[i - 1] = tmp;
            i--;
        }
        handle = GT_LOAD_P(GtPoolBlock, vol->pages[i].handle);
        data = gt_pool_lock(pool, handle);
        GT_STORE_P(vol->locked_page , handle);
        return data;
    }

    start = GT_LOAD_P(u16, vol->page_bounds)[page];
    units = GT_LOAD_P(u16, vol->page_bounds)[page + 1] - start;
    bytes = units * 0x40;
    toc_offset = vol->toc_offset;
    while ((handle = gt_pool_alloc(pool, bytes)) == 0) {
        vol->page_count--;
        gt_pool_free(pool, GT_LOAD_P(GtPoolBlock, vol->pages[vol->page_count].handle));
    }
    if (vol->page_count == GT_VOL_MAX_PAGES) {
        vol->page_count = GT_VOL_MAX_PAGES - 1;
        gt_pool_free(pool, GT_LOAD_P(GtPoolBlock, vol->pages[GT_VOL_MAX_PAGES - 1].handle));
    }

    count = vol->page_count;
    i = 0;
    if (count > 0) {
        cls = volume_page_size_class(units & 0xFF);
        for (; i < count; i++) {
            cur_cls = volume_page_size_class(vol->pages[i].units);
            if (cls < cur_cls)
                break;
            if (cls == cur_cls && depth < vol->pages[i].depth)
                break;
        }
    }
    for (j = count; j > i; j--)
        vol->pages[j] = vol->pages[j - 1];
    vol->pages[i].depth = depth;
    vol->pages[i].units = (u8)units;
    GT_STORE_P(vol->pages[i].handle , handle);
    vol->pages[i].page = (u16)page;
    vol->page_count++;

    data = gt_pool_lock(pool, handle);
    if (vol->magic == GT_VOL_MAGIC)
        volume_read_raw(vol, toc_offset + start * 0x40, data, bytes);
    else if (vol->magic == GT_VOL_MAGIC_PACKED)
        volume_inflate_page(data, (const u8 *)GT_LOAD_P(u16, vol->page_bounds) + start);
    else
        gt_memset(data, 0, bytes);
    GT_STORE_P(vol->locked_page , handle);
    return data;
}
