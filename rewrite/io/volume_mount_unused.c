/* GT PSP EBOOT 0x0030E5F0 - byte-identical twin of volume_mount (0x30E180); no caller in the image. */
#include "gtvol.h"

void volume_mount_unused(GtVol *vol, const char *vol_path, const char *mount_name, u32 limit)
{
    volume_ctor(vol, vol_path, mount_name, limit);
    GT_STORE_P(vol->mount.owner , vol);
    GT_STORE_P(vol->mount.next , GT_LOAD_P(GtMountLink, gt_mount_list_00573350));
    GT_STORE_P(gt_mount_list_00573350 , &vol->mount);
}
