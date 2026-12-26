/* GT PSP EBOOT 0x00025490 - register the organizer person global into the object and return it. */
#include "r1_raceui.h"

extern GT_PTR32(const void) const raceui_global_004deb8c;
extern void raceui_report_0024f224(GtObjectPrefix *owner, const R1RacePointerSlot *slot);

void *morganizer_getperson_callee(GtObjectPrefix *owner)
{
    R1RacePointerSlot slot;

    GT_STORE_P(slot.value , GT_LOAD_P(const void, raceui_global_004deb8c));
    raceui_report_0024f224(owner, &slot);
    return owner;
}
