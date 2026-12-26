/* GT PSP EBOOT 0x00002384 - GameRecord.InitializeGameRecord native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_initialize_game_record(GT_PTR32(GtAdhocObject) *result, u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocGameRecord *record;
    void *data;

    (void)result;
    if ((s32)argc <= 0)
        return;
    holder = 0;
    gt_argument_as_record_00253854((GT_PTR32(GtAdhocObject) *) &holder, argv);
    if (holder == 0)
        gt_assert_fail(s_STRecord_00493dd8);
    record = (GtAdhocGameRecord *)(void *)holder;
    data = GT_LOAD_P(void, record->data);
    if (data == 0) {
        GtAdhocGameRecordData *stdata;

        if (GT_LOAD_P(void, record->stdata) == 0)
            gt_assert_fail(s_STData_00493dbc);
        stdata = (GtAdhocGameRecordData *)GT_LOAD_P(void, record->stdata);
        data = GT_LOAD_P(void, stdata->payload);
    }
    gt_holder_release(&holder);
    gt_initialize_game_record_00001d9c(data);
}
