/* GT PSP EBOOT 0x00144B54 - set bytes +0x16/+0x17 and upgrade signed byte +3 to 2 when below 2. */
#include "r3_batch.h"

void batch_00144b54_set_state_bytes(R3DriverInput *self, u32 v16, u32 v17)
{
    s32 old = (s32)self->mode_03;
    self->byte_16 = (u8)v16;
    self->byte_17 = (u8)v17;
    if (old < 2)
        self->mode_03 = 2;
}
