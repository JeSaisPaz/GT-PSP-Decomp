/* GT PSP EBOOT 0x00026D6C - morganizer_set_use_auto_in_car_replay. */
#include "race.h"

void morganizer_set_use_auto_in_car_replay(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    OrganizerHandle *h;
    OrganizerCamera *camera;
    u8 value;

    (void)out;
    if (argc < 1)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    camera = organizer_camera_0005a710(h);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    value = (u8)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_bool)(GT_LOAD_P(GtHObject, argv[0]));
    camera_set_use_auto_in_car_replay_00113acc(camera, value);
}
