/* GT PSP EBOOT 0x0030DE84 - [vslot 0x1C] is `path` under this file system's mount point ("/")? */
#include "gtvol.h"

u32 volume_owns_path(GtVol *vol, const char *path)
{
    return gt_path_is_under(GT_LOAD_P(const char, vol->mount_name), path);
}
