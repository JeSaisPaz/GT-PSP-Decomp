/* GT PSP EBOOT 0x0002A548 - morganizer_set_data_synchronize_at_start. */
#include "race.h"

void morganizer_set_data_synchronize_at_start(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                              GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    RaceState *state;
    u8 enabled;

    if (argc < 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    state = core_accessors_0005adf8(h);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    enabled = (u8)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_bool)(GT_LOAD_P(GtHObject, argv[0]));
    state->data_synchronize_at_start = enabled ^ 1;
    gt_hvalue_new_int(&result, 0);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}
