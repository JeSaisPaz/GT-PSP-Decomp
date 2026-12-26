/* GT PSP EBOOT 0x0030DFF8 - [vslot 0x8C] current position of an open file. */
#include "gtvol.h"

s64 volume_tell(GtVol *vol, GtFsRequest *req)
{
    (void)vol;
    if (req->not_seekable != 0) {
        req->error = GT_FS_ENOSYS;
        return -1;
    }
    return GT_LOAD_P(GtVolOpenFile, req->file)->pos;
}
