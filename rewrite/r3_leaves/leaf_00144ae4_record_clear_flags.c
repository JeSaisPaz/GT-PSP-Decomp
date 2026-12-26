/* GT PSP EBOOT 0x00144ae4 - clear the flag/counter bytes of a 0x20-byte record. */
#include "r3_leaves.h"

void leaf_00144ae4_record_clear_flags(R3DriverInput *self)
{
    self->byte_16 = 0u;
    self->byte_00 = 0u;
    self->byte_01 = 0u;
    self->byte_02 = 0u;
    self->mode_03 = 0;
    self->steer_04 = 0;
    self->byte_06 = 0u;
    self->byte_07 = 0u;
    self->pedal_08 = 0;
    self->pedal_0A = 0;
    self->pedal_0C = 0;
    self->pedal_0E = 0;
    self->pedal_10 = 0;
    self->reserved_12[0] = 0u;
    self->reserved_12[1] = 0u;
    self->reserved_12[2] = 0u;
    self->reserved_12[3] = 0u;
    self->byte_17 = 0u;
    self->reserved_18[0] = 0u;
    self->reserved_18[1] = 0u;
    self->reserved_18[2] = 0u;
    self->reserved_18[3] = 0u;
    self->reserved_18[4] = 0u;
    self->reserved_18[5] = 0u;
    self->reserved_18[6] = 0u;
    self->reserved_18[7] = 0u;
}
