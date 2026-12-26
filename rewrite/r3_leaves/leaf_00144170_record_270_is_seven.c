/* GT PSP EBOOT 0x00144170 - whether record(+0xC)+0x270 is 7. */
#include "r3_leaves.h"

u32 leaf_00144170_record_270_is_seven(R3SpecHolderC *self)
{
    return GT_LOAD_P(R3CarSpec, self->spec)->gear_profile.mode_00 == 7u ? 1u : 0u;
}
