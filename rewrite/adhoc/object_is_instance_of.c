/* GT PSP EBOOT 0x00274c6c - Object.isInstanceOf native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_object_is_instance_of(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                 u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *cls GT_SLOT_INIT;
    GtAdhocObject *object;
    u32 is;

    (void)argc;
    cls = 0;
    adhoc_as_class_0028e548(&cls, argv);
    object = GT_LOAD_P(GtAdhocObject, *self);
    if (object == 0)
        gt_assert_fail(s_HObject_004ace38);
    if (cls == 0)
        gt_assert_fail(s_HClass_004acf18);
    is = gt_object_matches_group_272f20(object, cls);
    gt_ad_hoc_return_bool(result, is);
    return gt_holder_release(&cls);
}
