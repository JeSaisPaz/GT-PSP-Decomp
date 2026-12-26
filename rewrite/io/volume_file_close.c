/* GT PSP EBOOT 0x0030ECA8 - [vslot 0x78] close an open file and return its state to the handle pool. */
#include "gtvol.h"

s32 volume_file_close(GtVol *vol, GtFsRequest *req)
{
    GtVolOpenFile *file;
    s32 fd;
    s32 r;
    /* Match the original's 0x20-byte frame: callees store stack addresses in globals. */
    volatile u32 pad[2] __attribute__((unused));

    pad[0] = (vol != 0);
    pad[1] = 0;

    gt_fs_drop_request(vol, req);
    file = GT_LOAD_P(GtVolOpenFile, req->file);
    if (file == 0) {
        req->error = GT_FS_EBADF;
        return -1;
    }
    fd = file->fd;
    gt_mutex_lock(&gtvol_handle_lock_005437f0);
    gt_handle_free(gtvol_handle_pool_005437d4, file);
    gt_mutex_unlock(&gtvol_handle_lock_005437f0);
    GT_STORE_P(req->file , 0);
    r = gt_io_close(fd);
    if (r != 0) {
        req->error = gt_io_error(r);
        return -1;
    }
    return 0;
}
