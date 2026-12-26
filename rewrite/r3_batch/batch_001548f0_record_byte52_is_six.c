/* GT PSP EBOOT 0x001548F0 - whether record(+0xC) byte +0x52 is 6. */
#include "r3_batch.h"

u32 batch_001548f0_record_byte52_is_six(R3SpecHolderC *self)
{
    return GT_LOAD_P(R3CarSpec, self->spec)->kind_52 == 6u ? 1u : 0u;
}
