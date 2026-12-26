/* GT PSP EBOOT 0x0022468c - MProductInformation.GetVersionBranch native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mproduct_information_get_version_branch(GT_PTR32(GtAdhocObject) *result)
{
    const char *branch;

    branch = gt_version_branch_002b99b8();
    gt_adhoc_return_text(result, branch);
}
