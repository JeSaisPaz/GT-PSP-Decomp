/* GT PSP EBOOT 0x0030EABC - [vslot 0x88] seek an open file (whence 0 SET, 1 CUR, 2 END; only the
 * low word of offset is used).  Any other whence rewinds to 0 without a range check. */
#include "gtvol.h"

s64 volume_seek(GtVol *vol, GtFsRequest *req, s32 whence, s64 offset)
{
    GtVolOpenFile *file;
    u32 end;
    u32 target;
    s64 r;

    if (req->not_seekable != 0) {
        req->error = GT_FS_ENOSYS;
        return -1;
    }
    file = GT_LOAD_P(GtVolOpenFile, req->file);
    end = file->pos + file->remaining;
    if (whence == 1 || whence == 2 || whence == 0) {
        if (whence == 1)
            target = file->pos + (u32)offset;
        else if (whence == 2)
            target = end + (u32)offset;
        else
            target = (u32)offset;
        if ((s32)target < 0 || target > end) {
            req->error = GT_FS_EINVAL;
            return -1;
        }
    } else {
        target = 0;
    }
    if (file->source > 0) {
        r = gt_io_lseek(file->fd, target + file->base, PSP_SEEK_SET);
        if (r >= 0)
            goto done;
        volume_file_use_disc(vol, req);
    }
    r = gt_io_lseek(file->fd, target + file->base, PSP_SEEK_SET);
    if (r < 0) {
        req->error = gt_io_error((s32)r);
        return -1;
    }
done:
    target = (u32)r - file->base;
    file->remaining = end - target;
    file->pos = target;
    return target;
}
