/* GT PSP EBOOT 0x00224e18 - MProductInformation.GetGameProductNumberShort native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mproduct_information_get_game_product_number_short(GT_PTR32(GtAdhocObject) *result)
{
    const char *number;

    number = gt_product_number_short_002b9c6c();
    gt_adhoc_return_text(result, number);
}
