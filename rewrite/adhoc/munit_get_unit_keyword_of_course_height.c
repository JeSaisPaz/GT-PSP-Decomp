/* GT PSP EBOOT 0x00221e34 - MUnit.GetUnitKeywordOfCourseHeight native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_munit_get_unit_keyword_of_course_height(GT_PTR32(GtAdhocObject) *result)
{
    const char *keyword;

    keyword = GT_LOAD_P(const char, s_course_height_keywords_004dabb0[gt_length_unit_0056550c]);
    gt_adhoc_return_text(result, keyword);
}
