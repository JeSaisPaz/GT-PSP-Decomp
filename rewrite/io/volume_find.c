/* GT PSP EBOOT 0x0030FB84 - [vslot 0xA4] resolve a volume path ("dir/sub/name", no leading '/',
 * case-sensitive; extra '/' between components are skipped) to a GtVolFileInfo.
 *
 * Walks from page 0: in each page the component is binary-searched; index pages redirect to child
 * page (high << 8) | low, folder entries of directories to page ((flags >> 2) << 8) | low.  File
 * entries carry varint offset/0x40, varint stored size and, when compressed, varint size.
 * Returns 1 and fills out (kind = GT_FS_OK) when found, 0 otherwise.  Holds read_lock. */
#include "gtvol.h"

u32 volume_find(GtVol *vol, GtVolFileInfo *out, const char *path)
{
    const u8 *cursor_50 GT_SLOT_INIT; /* frame slot sp-0x50: entry field reader */
    const u8 *page;
    const u8 *entry;
    const char *end;
    const char *next;
    u32 flags;
    u32 high;
    u32 offset;
    u32 stored;
    u32 folder_depth;
    u32 index_depth;

#if !GT_GUEST_LAYOUT
    {
        /* A file of ours that the volume's table does not name (runtime/vfs/vol.hpp VolOverride::aside). */
        u32 gt_native_volume_file(const char *name, u32 *file);
        u32 file[4]; /* offset in 0x40 units, stored size, packed, size */

        if (gt_native_volume_file(path, file) != 0) {
            out->stat.kind = GT_FS_OK;
            out->stat.type = file[2] != 0 ? GT_VOL_FILE_PACKED : GT_VOL_FILE;
            if (file[2] != 0)
                out->stat.packed = 1;
            out->stat.size_lo = file[3];
            out->stat.size_hi = 0;
            out->offset_units = file[0];
            out->stat.stored_lo = file[1];
            out->stat.stored_hi = 0;
            return 1;
        }
    }
#endif
    folder_depth = 0;
    gt_mutex_lock(&vol->read_lock);
    page = volume_get_page(vol, 0, 0);
    for (;;) {
        end = path_component_end(path);
        next = path_skip_slashes(end);
        index_depth = folder_depth;
        for (;;) {
            flags = gtvol_sbox_0048ebc0[page[0]];
            entry = volume_search_page(vol, page, path, end - path);
            if (entry == 0)
                goto not_found;
            if ((flags & 1) == 0)
                break;
            /* index page: descend to the child page that holds this name */
            high = gtvol_sbox_0048ebc0[entry[0]];
            cursor_50 = volume_skip_name(entry);
            page = volume_get_page(vol, (u16)((high << 8) | gtvol_sbox_0048ebc0[cursor_50[0]]),
                                   index_depth);
            index_depth++;
        }
        cursor_50 = volume_skip_name(entry);
        flags = gtvol_sbox_0048ebc0[entry[0]];
        if (*next == '\0')
            break;
        if ((flags & 1) == 0)
            goto not_found; /* a file in the middle of the path */
        page = volume_get_page(vol, (u16)(((flags >> 2) << 8) | gtvol_sbox_0048ebc0[cursor_50[0]]),
                               folder_depth);
        folder_depth += 4;
        path = next;
    }

    out->stat.kind = GT_FS_OK;
    if ((flags & 1) != 0) {
        out->stat.type = GT_VOL_DIR;
    } else {
        offset = volume_read_varint((GT_PTR32(const u8) *) &cursor_50);
        stored = volume_read_varint((GT_PTR32(const u8) *) &cursor_50);
        if ((flags & 2) != 0) {
            out->stat.type = GT_VOL_FILE_PACKED;
            out->stat.packed = 1;
            out->stat.size_lo = volume_read_varint((GT_PTR32(const u8) *) &cursor_50);
            out->stat.size_hi = 0;
        } else {
            out->stat.type = GT_VOL_FILE;
            out->stat.size_lo = stored;
            out->stat.size_hi = 0;
        }
        out->offset_units = offset;
        out->stat.stored_lo = stored;
        out->stat.stored_hi = 0;
    }
    gt_mutex_unlock(&vol->read_lock);
    return 1;

not_found:
    gt_mutex_unlock(&vol->read_lock);
    return 0;
}
