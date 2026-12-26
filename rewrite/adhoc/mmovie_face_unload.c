/* GT PSP EBOOT 0x001bd1d0 - MMovieFace.unload native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mmovie_face_unload(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *face GT_SLOT_INIT;

    (void)result;
    face = 0;
    adhoc_as_class_001bae4c(&face, self);
    if (face == 0)
        gt_assert_fail(s_MMovieFace_004a1eb4);
    gt_movie_face_unload_001bd0c8(face);
    return gt_holder_release(&face);
}
