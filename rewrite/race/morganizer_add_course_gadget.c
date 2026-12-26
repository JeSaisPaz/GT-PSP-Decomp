/* GT PSP EBOOT 0x0002CFCC - morganizer_add_course_gadget. */
#include "race.h"

void morganizer_add_course_gadget(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue pos_value;
    GtHValue param_value;
    GtHValue result;
    OrganizerHandle *h;
    RaceState *state;
    GtHValueArray *pos_array;
    GtHValueArray *param_array;
    GtHObject *element;
    s32 entry;
    s32 i;
    float pos[3] = {0.0f, 0.0f, 0.0f};
    float params[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    u32 gadget_id;

    if (argc <= 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    state = core_accessors_0005adf8(h);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    gt_hobject_to_array(&pos_value, argv + 1);
    pos_array = (GtHValueArray *)GT_LOAD_P(GtHObject, pos_value.object);
    for (i = 0; i < 3; i++) {
        element = GT_LOAD_P(GtHObject, GT_LOAD_P(GtHValue, pos_array->begin)[i].object);
        if (element == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        pos[i] = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_float, GT_LOAD_P(const GtHObjectVtbl, element->vtbl)->to_float)(element);
    }
    if (argc < 3) {
        gadget_id = organizer_get_course_gadget_000dc984(state, entry, pos, 0, 0, 0);
    }
    else {
        gt_hobject_to_array(&param_value, argv + 2);
        param_array = (GtHValueArray *)GT_LOAD_P(GtHObject, param_value.object);
        for (i = 0; i < 4; i++) {
            element = GT_LOAD_P(GtHObject, GT_LOAD_P(GtHValue, param_array->begin)[i].object);
            if (element == 0)
                gt_hvalue_throw(s_HObject_004962b4);
            params[i] = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_float, GT_LOAD_P(const GtHObjectVtbl, element->vtbl)->to_float)(element);
        }
        gadget_id = organizer_get_course_gadget_000dc984(state, entry, pos, params, 0, 0);
        gt_hvalue_release(&param_value);
    }
    gt_hvalue_new_int(&result, (s32)gadget_id);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    gt_hvalue_release(&pos_value);
}
