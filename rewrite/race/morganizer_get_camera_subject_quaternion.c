/* GT PSP EBOOT 0x0002AF30 - morganizer_get_camera_subject_quaternion. */
#include "race.h"

u32 morganizer_get_camera_subject_quaternion(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    GtHValue value;
    OrganizerHandle *h;
    OrganizerCamera *camera;
    GtHValueArray *array;
    float quaternion[4];
    s32 i;

    (void)argc;
    (void)argv;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    camera = organizer_camera_0005a710(h);
    camera_subject_quaternion_00113fac(quaternion, camera, 0);
    gt_harray_new_sized(&result, 4);
    array = (GtHValueArray *)GT_LOAD_P(GtHObject, result.object);
    for (i = 0; i < 4; i++) {
        gt_hvalue_new_float(&value, quaternion[i]);
        gt_hvalue_assign(&GT_LOAD_P(GtHValue, array->begin)[i], GT_LOAD_P(GtHObject, value.object));
        gt_hvalue_release(&value);
    }
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
