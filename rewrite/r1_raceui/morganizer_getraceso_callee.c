/* GT PSP EBOOT 0x00025314 - return the race-sort pointer at +0x18 plus 0x0c. */
#include "r1_raceui.h"

u32 morganizer_getraceso_callee(R1RaceOrganizer *self)
{
    return self->field_18 + 0x0cu;
}
