/* GT PSP EBOOT 0x0015759c - whether record(+0xC)+0x52 is 7. */
#include "r3_leaves.h"

u32 leaf_0015759c_record_byte52_seven(R3SpecHolderC *self)
{
    return GT_LOAD_P(R3CarSpec, self->spec)->kind_52 == 7u ? 1u : 0u;
}
