/* GT PSP EBOOT 0x00133af4 - 4-byte-aligned allocation thunk. */
#include "specdb.h"

void *specdb_alloc4_thunk(u32 size)
{
    return gt_alloc4(size);
}
