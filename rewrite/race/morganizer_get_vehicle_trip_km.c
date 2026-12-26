/* GT PSP EBOOT 0x0002B04C - morganizer_get_vehicle_trip_km. */
#include "race.h"

void morganizer_get_vehicle_trip_km(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    RaceState *state;
    RaceStateEntryObject *entry_object;
    s32 entry;
    s32 index;
    float km = -1.0f;

    if (argc < 0)
        return;
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    state = core_accessors_0005adf8(h);
    entry_object = race_state_entry_object_000d8d28(state, entry);
    if (entry_object != 0) {
        if (argc < 2) {
            km = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_28, GT_LOAD_P(const GtHObjectVtbl, entry_object->base.vtbl)->slot_28)(&entry_object->base, -1);
        }
        else {
            if (GT_LOAD_P(GtHObject, argv[1]) == 0)
                gt_hvalue_throw(s_HObject_004962b4);
            index = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
            km = GT_LOAD_FN(GtFn_GtHObjectVtbl_slot_28, GT_LOAD_P(const GtHObjectVtbl, entry_object->base.vtbl)->slot_28)(&entry_object->base, index);
        }
    }
    gt_hvalue_new_float(&result, km);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}
