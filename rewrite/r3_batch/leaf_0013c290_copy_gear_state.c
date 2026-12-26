/* GT PSP EBOOT 0x0013C290 - copy the gear source record into the owner switch state. */
#include "r3_batch.h"

void leaf_0013c290_copy_gear_state(R3GearHolder *self, const R3GearSource *source)
{
    R3GearSwitchState *owner = GT_LOAD_P(R3GearSwitchState, self->owner_08);
    u32 mapped;
    u8 state = 0;

    owner->gear_08 = source->gear_08;
    mapped = r3_fn_00149050(GT_LOAD_P(R3RaceGroup, self->group_00));
    if (mapped == 0u) {
        state = (u8)source->state_0A;
        if (source->state_0A == -1)
            state = owner->gear_08;
    }
    owner->state_09 = state;
    if (source->mode_05 == 1 || source->mode_05 == 3)
        owner->mode_06 = (u8)source->mode_05;
    else
        owner->mode_06 = source->mode_05 != 0 ? 2u : 0u;
}
