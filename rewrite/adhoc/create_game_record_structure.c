/* GT PSP EBOOT 0x00001fd0 - GameRecord.CreateGameRecordStructure native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_create_game_record_structure(GT_PTR32(GtAdhocObject) *result)
{
    GtAdhocObject *raw GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;

    raw = GT_LOAD_P(GtAdhocObject, gt_game_record_structure_004de8e4);
    value = 0;
    gt_holder_copy_record_0024f224((GT_PTR32(GtAdhocObject) *) &value, (GT_PTR32(GtAdhocObject) *) &raw);
    if (result != (GT_PTR32(GtAdhocObject) *) &value)
        gt_holder_assign(result, value);
    return gt_holder_release(&value);
}
