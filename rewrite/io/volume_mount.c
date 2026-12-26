/* GT PSP EBOOT 0x0030E180 - construct the volume and push it on the mounted file-system list.
 * Called once by the static initialiser: (0x004DD9E8, "disc0:/PSP_GAME/USRDIR/GT.VOL", "/", 0x7FFFFFFF). */
#include "gtvol.h"

void volume_mount(GtVol *vol, const char *vol_path, const char *mount_name, u32 limit)
{
    volume_ctor(vol, vol_path, mount_name, limit);
    GT_STORE_P(vol->mount.owner , vol);
    GT_STORE_P(vol->mount.next , GT_LOAD_P(GtMountLink, gt_mount_list_00573350));
    GT_STORE_P(gt_mount_list_00573350 , &vol->mount);
}
