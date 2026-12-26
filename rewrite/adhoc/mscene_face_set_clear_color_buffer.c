/* GT PSP EBOOT 0x000082d4 - MSceneFace.setClearColorBuffer native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mscene_face_set_clear_color_buffer(GT_PTR32(GtAdhocObject) *result,
                                              GT_PTR32(GtAdhocObject) *self,
                                              u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *flag;
    GtAdhocSceneFace *face;
    u32 done;
    s32 truth;

    done = 0;
    if ((s32)argc > 0) {
        holder = 0;
        adhoc_as_class_000078f8(&holder, self);
        flag = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (flag == 0)
            gt_assert_fail(s_HObject_00494418);
        truth = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, flag->vtbl)->to_int)(flag);
        if (holder == 0)
            gt_assert_fail(s_MSceneFace_0049448c);
        face = (GtAdhocSceneFace *)(void *)holder;
        gt_scene_set_clear_color_00007bf4(GT_LOAD_P(GtAdhocObject, face->scene), truth != 0 ? 1u : 0u);
        gt_holder_release(&holder);
        done = 1;
    }
    gt_ad_hoc_return_int(result, done);
}
