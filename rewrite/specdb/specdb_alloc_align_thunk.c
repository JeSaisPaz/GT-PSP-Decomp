/* GT PSP EBOOT 0x00133afc - Aligned allocation thunk. */
#include "specdb.h"

void *specdb_alloc_align_thunk(u32 align, u32 size)
{
    return gt_alloc_aligned(align, size);
}
