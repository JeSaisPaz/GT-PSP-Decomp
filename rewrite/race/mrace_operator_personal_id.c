/* GT PSP EBOOT 0x00024374 - mrace_operator_personal_id. */
#include "race.h"

void mrace_operator_personal_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue param;
    RaceOperatorHandle *h;
    RaceParameterHandle *param_handle;
    u64 personal_id;

    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    if (argc < 1) {
        personal_id = race_operator_personal_id(h);
        gt_hvalue_new_long_00259ee8(&result, gt_ptr_from_u32(0), (u32) personal_id, (u32) (personal_id >> 32));
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    } else {
        adhoc_as_class_00043008(&param, argv);
        if (GT_LOAD_P(GtHObject, param.object) == 0)
            gt_hvalue_throw(s_MRaceParameter_004961b4);
        param_handle = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, param.object));
        (void)param_handle;
        gt_hvalue_release(&param);
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_00495b24);
        personal_id = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_long)(GT_LOAD_P(GtHObject, argv[0]));
        race_operator_set_personal_id(h, 0, (u32)personal_id, (u32)(personal_id >> 32));
    }
}
