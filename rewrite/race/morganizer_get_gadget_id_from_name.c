/* GT PSP EBOOT 0x0002D2C0 - morganizer_get_gadget_id_from_name. */
#include "race.h"

void morganizer_get_gadget_id_from_name(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue name_value;
    GtHValue result;
    OrganizerHandle *h;
    RaceState *state;
    s32 id;
    u8 tag = 0;

    if (argc <= 0)
        return;
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_string)(&name_value, GT_LOAD_P(GtHObject, argv[0]));
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    state = core_accessors_0005adf8(h);
    id = race_state_gadget_id_from_name_000d6f90(state, (const char *)GT_LOAD_P(GtHObject, name_value.object));
    gt_hvalue_new_int(&result, id);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    gt_hstring_release_object(GT_LOAD_P(GtHObject, name_value.object), &tag);
}
