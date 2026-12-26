/* GT PSP EBOOT 0x0002B7A0 - morganizer_start_session. */
#include "race.h"

void morganizer_start_session(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    struct {
        GtHValue p0;              /* +0x00: MRaceParameter holder */
        GtHValue p4;              /* +0x04: result holder */
        GtHValue p8[2];           /* +0x08: MOrganizer holder (8 bytes in the original frame) */
        volatile u8 pad[4];       /* keeps the original 0x40 frame */
    } frame;
    OrganizerHandle *organizer;
    RaceParameterHandle *param = 0;
    GtHObject *member;
    volatile u8 flag1 = 0;
    volatile u8 flag2 = 0;
    volatile u8 flag3 = 0;
    u8 built_param = 0;
    u32 result;

    if (argc <= 0)
        return;
    frame.pad[0] = 0;
    (void)frame.pad[0];
    if (argc > 1) {
        member = GT_LOAD_P(GtHObject, argv[1]);
        if (member == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        flag1 = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, member->vtbl)->to_int)(member) != 0;
    }
    if (argc > 2) {
        member = GT_LOAD_P(GtHObject, argv[2]);
        if (member == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        flag2 = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, member->vtbl)->to_int)(member) != 0;
    }
    if (argc > 3) {
        member = GT_LOAD_P(GtHObject, argv[3]);
        if (member == 0)
            gt_hvalue_throw(s_HObject_004962b4);
        flag3 = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, member->vtbl)->to_int)(member) != 0;
    }
    adhoc_as_class_000257a8(&frame.p8[0], ctx);
    if (GT_LOAD_P(GtHObject, frame.p8[0].object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    organizer = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, frame.p8[0].object));
    gt_hvalue_release(&frame.p8[0]);

    if (GT_LOAD_P(GtHObject, argv[0]) != 0) {
        adhoc_as_class_00043008(&frame.p0, argv);
        if (GT_LOAD_P(GtHObject, frame.p0.object) == 0)
            gt_hvalue_throw(s_MRaceParameter_0049630c);
        param = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, frame.p0.object));
        built_param = 1;
    }
    result = organizer_start_session_impl_0005dcb0(organizer, param, flag1, flag2, flag3, 0);
    gt_hvalue_new_bool_00293a6c(&frame.p4, (u8)result);
    if (out != &frame.p4)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, frame.p4.object));
    gt_hvalue_release(&frame.p4);
    if (built_param)
        gt_hvalue_release(&frame.p0);
}
