/* GT PSP EBOOT 0x00224ce4 - MProductInformation.GetGameRegionCode native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mproduct_information_get_game_region_code(GT_PTR32(GtAdhocObject) *result)
{
    GtAdhocString *chars GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;
    u8 tmp[16];

    chars = 0;
    value = 0;
    gt_string_from_cstr(&chars, gt_game_region_code_002b9c28(), tmp);
    gt_new_string_object_002692d4((GT_PTR32(GtAdhocObject) *) &value, (GT_PTR32(GtAdhocString) *) &chars);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    gt_holder_release(&value);
    gt_string_drop_cow(chars, tmp);
}
