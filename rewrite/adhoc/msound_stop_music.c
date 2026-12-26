/* GT PSP EBOOT 0x00231648 - MSound.stopMusic native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_msound_stop_music(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *holder GT_SLOT_INIT;

    (void)result;
    holder = 0;
    adhoc_as_class_002314ec(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MSound_004a8f04);
    gt_sound_stop_music_00231088(holder);
    return gt_holder_release(&holder);
}
