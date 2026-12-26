/* GT PSP EBOOT 0x00149074 - whether the race group mode word at +0xDC is 1. */
#include "r3_batch.h"

u32 batch_00149074_mode_is_one(const R3RaceGroup *self)
{
    return self->mode_DC == 1u ? 1u : 0u;
}
