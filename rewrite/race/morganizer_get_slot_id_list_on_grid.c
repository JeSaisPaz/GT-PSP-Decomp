/* GT PSP EBOOT 0x0002C350 - morganizer_get_slot_id_list_on_grid. */
#include "race.h"

u32 morganizer_get_slot_id_list_on_grid(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue value;
    OrganizerHandle *h;
    RaceState *state;
    GtHValueArray *array;
    s32 count;
    s32 i;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    state = core_accessors_0005adf8(h);
    count = (s32)organizer_entry_count_0005ac1c(h);
    gt_harray_new_sized(&result, (u32)count);
    array = (GtHValueArray *)GT_LOAD_P(GtHObject, result.object);
    for (i = 0; i < count; i++) {
        u32 slot_id = race_parameter_get_slot_id_on_grid_000d2294(&state->race_parameter, i);
        gt_hvalue_new_int(&value, (s32)slot_id);
        if (&GT_LOAD_P(GtHValue, array->begin)[i] != &value)
            gt_hvalue_assign(&GT_LOAD_P(GtHValue, array->begin)[i], GT_LOAD_P(GtHObject, value.object));
        gt_hvalue_release(&value);
    }
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
