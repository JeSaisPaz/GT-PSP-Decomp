/* GT PSP EBOOT 0x0021c514 - MSystemBGM.getContextSize native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_msystembgm_get_context_size(GT_PTR32(GtAdhocObject) *result)
{
    u32 size;

    size = gt_bgm_context_size_002bf29c();
    gt_ad_hoc_return_int(result, size);
}
