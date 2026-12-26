/* GT PSP EBOOT 0x00223f20 - MProductInformation.GetParentalLevel native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mproduct_information_get_parental_level(GT_PTR32(GtAdhocObject) *result)
{
    u32 level;

    level = gt_parental_level_002b9a84();
    gt_ad_hoc_return_int(result, level);
}
