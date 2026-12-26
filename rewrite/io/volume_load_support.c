/* GT PSP EBOOT 0x0030F358 - [vslot 0xA8] load libsuppreacc.prx and start it for this product number. */
#include "gtvol.h"

s32 volume_load_support(GtVol *vol)
{
    gt_module_load(vol->support_module);
    return scesupPreAcc_0x86debd66(gt_param_string(s_GameProductNumberShort_004b0b88, 0));
}
