/* GT PSP EBOOT 0x0002A8B0 - morganizer_get_camear_meter_disp_mode. */
#include "race.h"

u32 morganizer_get_camear_meter_disp_mode(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                           GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    OrganizerHandle *h;
    OrganizerCamera *camera;
    s32 mode;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    camera = organizer_camera_0005a710(h);
    mode = camera_meter_disp_mode_00113a98(camera);
    gt_hvalue_new_int(&result, mode == 0 ? 1 : 0);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
