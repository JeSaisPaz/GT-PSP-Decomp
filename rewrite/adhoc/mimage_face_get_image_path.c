/* GT PSP EBOOT 0x001df334 - MImageFace.getImagePath native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mimage_face_get_image_path(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                      u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *face GT_SLOT_INIT;
    GtAdhocObject *arg;
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocString *text GT_SLOT_INIT;
    u8 tmp[16];

    if (argc == 0u) {
        face = 0;
        adhoc_as_class_001dd104(&face, self);
        if (face == 0)
            gt_assert_fail(s_MImageFace_004a37a4);
        value = 0;
        gt_new_string_object_002692d4((GT_PTR32(GtAdhocObject) *) &value, gt_image_face_path_001dba28(face));
        if (result != (GT_PTR32(GtAdhocObject) *) &value)
            gt_holder_assign(result, value);
        gt_holder_release(&value);
        gt_holder_release(&face);
    } else if (argc == 1u) {
        face = 0;
        adhoc_as_class_001dd104(&face, self);
        if (face == 0)
            gt_assert_fail(s_MImageFace_004a37a4);
        arg = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004a3770);
        text = 0;
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_string, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_string)((GT_PTR32(GtAdhocString) *) &text, arg);
        gt_image_face_set_path_001df200(face, (GT_PTR32(GtAdhocString) *) &text);
        gt_string_drop_cow(text, tmp);
        gt_holder_release(&face);
    }
}
