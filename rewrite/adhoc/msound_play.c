/* GT PSP EBOOT 0x00232608 - MSound.play native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_msound_play(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                       u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocString *name GT_SLOT_INIT;
    GtAdhocObject *holder GT_SLOT_INIT;
    u8 tmp[16];

    (void)result;
    if ((s32)argc <= 0)
        return;
    if (GT_LOAD_P(GtAdhocObject, argv[0]) == 0)
        gt_assert_fail(s_HObject_004a8eb8);
    name = 0;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_string, GT_LOAD_P(const GtAdhocValueVtbl, GT_LOAD_P(GtAdhocObject, argv[0])->vtbl)->to_string)((GT_PTR32(GtAdhocString) *) &name, GT_LOAD_P(GtAdhocObject, argv[0]));
    if ((s32)argc < 2) {
        holder = 0;
        adhoc_as_class_002314ec(&holder, self);
        if (holder == 0)
            gt_assert_fail(s_MSound_004a8f04);
        gt_sound_play_00230da8(holder, name);
        gt_holder_release(&holder);
    } else {
        float value;

        holder = 0;
        adhoc_as_class_002314ec(&holder, self);
        if (holder == 0)
            gt_assert_fail(s_MSound_004a8f04);
        if (GT_LOAD_P(GtAdhocObject, argv[1]) == 0)
            gt_assert_fail(s_HObject_004a8eb8);
        value = gt_ad_hoc_to_float(GT_LOAD_P(GtAdhocObject, argv[1]));
        gt_sound_play_with_00230d98(holder, name, value);
        gt_holder_release(&holder);
    }
    gt_string_drop_cow(name, tmp);
}
