/* GT PSP EBOOT 0x0002F0DC - morganizer_get_car_best_order_list. */
#include "race.h"

u32 morganizer_get_car_best_order_list(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue value;
    OrganizerHandle *h;
    RaceDisplayData *display;
    RaceDisplayState *state;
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
    display = organizer_race_display_0005ae58(h);
    state = race_display_state_0008f768(display);
    count = state->best_order_count;
    gt_harray_new_sized(&result, (u32)count);
    array = (GtHValueArray *)GT_LOAD_P(GtHObject, result.object);
    for (i = 0; i < count; i++) {
        gt_hvalue_new_int(&value, state->best_order_list[i]);
        gt_hvalue_assign(&GT_LOAD_P(GtHValue, array->begin)[i], GT_LOAD_P(GtHObject, value.object));
        gt_hvalue_release(&value);
    }
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
