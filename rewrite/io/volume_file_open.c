/* GT PSP EBOOT 0x00310864 - [vslot 0x7C] open a node's data for reading.  The request gets a
 * GtVolOpenFile from the 32-entry pool; data comes from the Memory Stick install when one is
 * valid, else from GT.VOL.  remaining = stored size (packed files are read still compressed).
 * Returns the fd, or < 0 (request error GT_FS_ENOENT when the data cannot be opened). */
#include "gtvol.h"

/* Original frame layout (0xb0): generation at sp+0, info at sp+8, result at sp+0x50.
 * stat_init leaves field_0c of its output untouched, so result must sit at the same
 * stack address relative to the entry sp as in the EBOOT (gate compares final memory).
 * gt-stack8: result's untouched field_0c is stale stack; this layout reproduces it only with
 * psp-gcc's default 8-byte frame alignment (G3 native risk, note 65). */
typedef struct FileOpenFrame {
    s32 generation;
    u32 pad_04;
    GtVolFileInfo info;
    u32 pad_48[2];
    GtVolFileInfo result;
} FileOpenFrame;

s32 volume_file_open(GtVol *vol, GtFsRequest *req)
{
    FileOpenFrame frame;
    GtFsNode *node;
    GtVolOpenFile *file;
    u32 size;
    u32 base;
    s32 fd;

    node = GT_LOAD_P(GtFsNode, req->node);
    if (node->special != 0)
        return -1;
    GT_LOAD_FN(GtFn_GtVolVtbl_stat_node, GT_LOAD_P(const GtVolVtbl, vol->vtbl)->stat_node)(&frame.result, vol, node);
    frame.info = frame.result;
    node->stat = frame.info.stat;
    if (node->stat.kind != GT_FS_OK)
        return -1;
    size = node->stat.stored_lo;
    frame.generation = -1;
    fd = volume_open_data(vol, frame.info.offset_units, &frame.generation);
    if (fd < 0) {
        req->error = GT_FS_ENOENT;
        return fd;
    }
    gt_fs_bind_request(vol, req);
    gt_mutex_lock(&gtvol_handle_lock_005437f0);
    file = gt_handle_alloc(gtvol_handle_pool_005437d4, 0);
    gt_mutex_unlock(&gtvol_handle_lock_005437f0);
    file->fd = fd;
    base = frame.info.offset_units * 0x40;
    if (frame.generation < 0)
        base += vol->data_offset;
    file->base = base;
    file->remaining = size;
    file->pos = 0;
    file->source = frame.generation;
    GT_STORE_P(req->file , file);
    return fd;
}
