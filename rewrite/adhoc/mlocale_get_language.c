/* GT PSP EBOOT 0x0023961c - MLocale.getLanguage native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mlocale_get_language(GT_PTR32(GtAdhocObject) *result)
{
    const char *name;

    name = gt_language_name_00345634(gt_current_language_00565524);
    gt_adhoc_return_text(result, name);
}
