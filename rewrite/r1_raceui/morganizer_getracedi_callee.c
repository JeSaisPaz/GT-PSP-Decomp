/* GT PSP EBOOT 0x0001e1bc - register the race-difficulty global into the object and return it. */
#include "r1_raceui.h"

extern GT_PTR32(const void) const raceui_global_004deb14;
extern void raceui_report_0024f224(GtObjectPrefix *owner, const R1RacePointerSlot *slot);

void *morganizer_getracedi_callee(GtObjectPrefix *owner)
{
    R1RacePointerSlot slot;

    GT_STORE_P(slot.value , GT_LOAD_P(const void, raceui_global_004deb14));
    raceui_report_0024f224(owner, &slot);
    return owner;
}
