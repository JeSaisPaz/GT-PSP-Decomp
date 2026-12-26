/* GT PSP EBOOT 0x0030E0BC - map a savedata/sce result to the installer's error code. */
#include "gtvol.h"

u32 volume_install_status(s32 sce_result)
{
    if (sce_result == (s32)GT_SCE_ERR_80A00032)
        return 3;
    if (sce_result == 0)
        return 0;
    return 2;
}
