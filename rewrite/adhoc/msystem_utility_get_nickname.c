/* GT PSP EBOOT 0x00227928 - MSystemUtility.getNickname native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_msystem_utility_get_nickname(GT_PTR32(GtAdhocObject) *result)
{
    char buffer[0x80];
    s32 status;

    gt_memzero(buffer, 0, 0x80);
    status = gt_system_param_string_0032ad6c(1, buffer, 0x80);
    if (status == 0)
        gt_adhoc_return_text(result, buffer);
    else
        gt_adhoc_return_text(result, s_default_nickname_0048a644);
}
