/* GT PSP EBOOT 0x0017a994 - MToolTipFace.remove native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mtooltip_face_remove(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *face GT_SLOT_INIT;

    (void)result;
    face = 0;
    adhoc_as_class_0017a844(&face, self);
    if (face == 0)
        gt_assert_fail(s_MToolTipFace_0049f400);
    gt_tooltip_remove_0017a3d0(face);
    return gt_holder_release(&face);
}
