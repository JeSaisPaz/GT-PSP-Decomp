/* GT PSP EBOOT 0x0002713C - morganizer_initialize_camera_mode. */
#include "race.h"

void morganizer_initialize_camera_mode(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    OrganizerHandle *h;
    u32 a;
    u32 b;
    u32 c;

    (void)out;
    if (argc <= 2)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    a = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_bool)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    b = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_bool)(GT_LOAD_P(GtHObject, argv[1]));
    if (GT_LOAD_P(GtHObject, argv[2]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    c = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[2])->vtbl)->to_bool)(GT_LOAD_P(GtHObject, argv[2]));
    organizer_initialize_camera_mode_0005a6f8(h, a, b, c);
}
