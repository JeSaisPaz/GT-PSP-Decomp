/* GT PSP EBOOT 0x00231b8c - MSound.fadeOutMusic native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_msound_fade_out_music(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self,
                                 u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    float seconds;

    (void)result;
    seconds = 1.0f;
    if (argc == 1) {
        if (GT_LOAD_P(GtAdhocObject, argv[0]) == 0)
            gt_assert_fail(s_HObject_004a8eb8);
        seconds = gt_ad_hoc_to_float(GT_LOAD_P(GtAdhocObject, argv[0]));
    }
    holder = 0;
    adhoc_as_class_002314ec(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MSound_004a8f04);
    gt_sound_fade_out_music_00231040(holder, seconds);
    return gt_holder_release(&holder);
}
