/* GT PSP EBOOT 0x00185890 - MTextFace.adjustScale native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mtext_face_adjust_scale(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *face GT_SLOT_INIT;

    (void)result;
    face = 0;
    adhoc_as_class_001856cc(&face, self);
    if (face == 0)
        gt_assert_fail(s_MTextFace_0049f9f0);
    gt_text_face_adjust_scale_0018530c(face);
    return gt_holder_release(&face);
}
