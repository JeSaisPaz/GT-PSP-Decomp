/* GT PSP EBOOT 0x00090e10 - mark writer full */
#include "r1b_leaves.h"

u32 writer_mark_full_00090e10(R1bWriter *self)
{
    self->full = 1;
    return 1u;
}
