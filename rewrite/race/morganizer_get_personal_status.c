/* GT PSP EBOOT 0x0002BBDC - morganizer_get_personal_status. */
#include "race.h"

void morganizer_get_personal_status(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue class_value;
    GtHValue result;
    OrganizerHandle *h;
    void *status;
    u64 personal_id;

    if (argc <= 0)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    personal_id = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_long)(GT_LOAD_P(GtHObject, argv[0]));
    status = organizer_find_personal_status_0005a41c(h, 0, (u32) personal_id, (u32) (personal_id >> 32));
    gt_hvalue_global_00025490(&class_value);
    if (GT_LOAD_P(GtHObject, class_value.object) == 0)
        gt_hvalue_throw(s_STStructure_004971d4);
    st_structure_new_0024eab8(&result, GT_LOAD_P(GtHObject, class_value.object), status, -1, 0, 0);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    gt_hvalue_release(&class_value);
}
