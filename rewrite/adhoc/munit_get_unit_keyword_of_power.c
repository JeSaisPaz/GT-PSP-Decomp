/* GT PSP EBOOT 0x00222068 - MUnit.GetUnitKeywordOfPower native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_munit_get_unit_keyword_of_power(GT_PTR32(GtAdhocObject) *result)
{
    const char *keyword;

    keyword = GT_LOAD_P(const char, s_power_keywords_004dabd8[gt_power_unit_00565510]);
    gt_adhoc_return_text(result, keyword);
}
