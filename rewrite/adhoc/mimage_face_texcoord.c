/* GT PSP EBOOT 0x001dd4c4 - MImageFace.Texcoord native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mimage_face_texcoord(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *face GT_SLOT_INIT;
    GtAdhocObject *arg;
    float u0;
    float v0;
    float u1;
    float v1;

    (void)result;
    if (argc != 4u)
        return;
    face = 0;
    adhoc_as_class_001dd104(&face, self);
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a3770);
    u0 = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_float)(arg);
    arg = GT_LOAD_P(GtAdhocObject, argv[1]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a3770);
    v0 = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_float)(arg);
    arg = GT_LOAD_P(GtAdhocObject, argv[2]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a3770);
    u1 = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_float)(arg);
    arg = GT_LOAD_P(GtAdhocObject, argv[3]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004a3770);
    v1 = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_float)(arg);
    if (face == 0)
        gt_assert_fail(s_MImageFace_004a37a4);
    gt_image_face_set_texcoord_001dc428(u0, v0, face, 0);
    if (face == 0)
        gt_assert_fail(s_MImageFace_004a37a4);
    gt_image_face_set_texcoord_001dc428(u1, v0, face, 1);
    if (face == 0)
        gt_assert_fail(s_MImageFace_004a37a4);
    gt_image_face_set_texcoord_001dc428(u1, v1, face, 2);
    if (face == 0)
        gt_assert_fail(s_MImageFace_004a37a4);
    gt_image_face_set_texcoord_001dc428(u0, v1, face, 3);
    gt_holder_release(&face);
}
