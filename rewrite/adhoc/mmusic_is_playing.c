/* GT PSP EBOOT 0x00237220 - MMusic.isPlaying native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mmusic_is_playing(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    u32 playing;

    holder = 0;
    adhoc_as_class_002369d0(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MMusic_004a9544);
    playing = gt_music_is_playing_00236788(holder);
    gt_ad_hoc_return_int(result, playing);
    return gt_holder_release(&holder);
}
