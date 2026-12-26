/* GT PSP EBOOT 0x00029580 - morganizer_set_world_camera_motion. */
#include "race.h"

void morganizer_set_world_camera_motion(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue motion;
    OrganizerHandle *h;
    OrganizerCamera *camera;
    u8 tag = 0;

    (void)out;
    if (argc <= 0)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    camera = organizer_camera_0005a710(h);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_string)(&motion, GT_LOAD_P(GtHObject, argv[0]));
    camera_set_world_camera_motion_00113960(camera, GT_LOAD_P(GtHObject, motion.object));
    gt_hstring_release_object(GT_LOAD_P(GtHObject, motion.object), &tag);
}
