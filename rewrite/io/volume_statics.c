/* GT PSP EBOOT 0x0030E490 - static init/fini of the module globals: the open-file handle pool
 * (32 x 0x14 bytes) with its lock, and the GAMEINST.SAVEDATA / GAMEINST.SAVESIZE install parameters. */
#include "gtvol.h"

void volume_statics(s32 initialize, s32 priority)
{
    if (initialize == 1) {
        if (priority == 0xFFFF) {
            gt_mutex_init(&gtvol_handle_lock_005437f0);
            gt_handles_init(gtvol_handle_pool_005437d4, gtvol_handle_storage_00543554, 0x280, 0x14);
            gt_sd_param_init(gtvol_install_data_param_00543540, s_GAMEINST_SAVEDATA_004b0b60,
                             gtvol_install_record_00543500);
            gt_sd_size_init(gtvol_install_size_param_005434c0, s_GAMEINST_SAVESIZE_004b0b74, 0x40);
        }
    } else if (initialize == 0 && priority == 0xFFFF) {
        gt_sd_size_fini(gtvol_install_size_param_005434c0);
        gt_sd_param_fini(gtvol_install_data_param_00543540);
        gt_handles_fini(gtvol_handle_pool_005437d4);
        gt_mutex_destroy(&gtvol_handle_lock_005437f0);
    }
}
