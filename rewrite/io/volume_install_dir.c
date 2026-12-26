/* GT PSP EBOOT 0x0030E62C - out = "ms0:/PSP/SAVEDATA" + "/" + GameProductNumberShort + SaveDataUserIdForGameInstall
 * (the install savedata directory, e.g. "ms0:/PSP/SAVEDATA/UCES01245-GAMEINST"). */
#include "gtvol.h"

GtPathBuf *volume_install_dir(GtPathBuf *out)
{
    GtPathBuf name_60;
    char text_54[0x40];

    GT_STORE_P(name_60.buf , text_54);
    name_60.cap = sizeof text_54;
    name_60.len = 0;
    text_54[0] = '\0';
    gt_str_assign(&name_60, gt_param_string(s_GameProductNumberShort_004b0b88, 0));
    gt_str_append(&name_60, gt_param_string(s_SaveDataUserIdForGameInstall_004b0ba0, 0));
    gt_path_assign(out, s_ms0__PSP_SAVEDATA_004b0bc0);
    gt_path_append(out, GT_LOAD_P(char, name_60.buf));
    return out;
}
