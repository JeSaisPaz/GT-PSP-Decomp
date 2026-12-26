/* GT PSP EBOOT 0x00039f78 - MSpecDB.getTunerLabel native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mspecdb_get_tuner_label(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    char buffer[0x100];
    const char *name;

    if (argc <= 0)
        return;
    name = gt_tuner_name_000377f8(argc, argv);
    (void)gt_snprintf_0033367c(buffer, 0x100, s_tuner_label_format_00498478, name);
    gt_adhoc_return_text(result, buffer);
}
