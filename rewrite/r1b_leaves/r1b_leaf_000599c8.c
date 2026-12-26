/* GT PSP EBOOT 0x000599c8 - RaceOperatorSlot clear driver mapping */
#include "r1b_leaves.h"

u8 *race_operator_slot_clear_driver(RaceOperatorSlot *self, u32 driver)
{
    self->driver_valid[driver] = 0;
    self->driver_slot_id[driver] = -1;
    return (u8 *)self + (driver << 2);
}
