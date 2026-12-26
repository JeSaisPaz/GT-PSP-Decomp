/* GT PSP EBOOT 0x0030E0E0 - [vslot 0xAC] shut down and unload libsuppreacc.prx (install savedata support). */
#include "gtvol.h"

void volume_unload_support(GtVol *vol)
{
    scesupPreAcc_0x049d3ece();
    gt_module_unload(vol->support_module);
}
