/* GT PSP EBOOT 0x0002A624 - morganizer_start_vehicle_pit_work. */
#include "race.h"

void morganizer_start_vehicle_pit_work(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    RacePitWorkRequest request;
    s32 entry;

    if (argc <= 5)
        return;
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    entry = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    request.field_01 = (u8)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
    if (GT_LOAD_P(GtHObject, argv[2]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    request.field_02 = (u8)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[2])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[2]));
    if (GT_LOAD_P(GtHObject, argv[3]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    request.field_03 = (u8)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[3])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[3]));
    if (GT_LOAD_P(GtHObject, argv[4]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    request.field_04 = (u16)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[4])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[4]));
    if (GT_LOAD_P(GtHObject, argv[5]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    request.field_06 = (u16)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[5])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[5]));
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    organizer_start_vehicle_pit_work_0005cad8(h, entry, &request);
    gt_hvalue_release(&self);
    gt_hvalue_new_int(&result, 1);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}
