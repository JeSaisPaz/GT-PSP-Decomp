/* GT PSP EBOOT 0x00248848 - pdistd.IsDebugVersion native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_pdistd_is_debug_version(GT_PTR32(GtAdhocObject) *result)
{
    gt_ad_hoc_return_int(result, 0);
}
