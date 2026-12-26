/* GT PSP EBOOT 0x00148F78 - race-record entry pointer plus 0x14AC. */
#include "r3_batch.h"

u8 *leaf_00148f78_record_plus_14ac(const R3LeafArray4 *self, u32 index)
{
    return r3_fn_00148f40(self, index)->field_14AC;
}
