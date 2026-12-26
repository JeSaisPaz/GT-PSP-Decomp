/* GT PSP EBOOT 0x00135178 - Load a file via the descriptor path and return its buffer. */
#include "specdb.h"

u8 *gtst_v2_alloc_file_buffer(GtSpecTbiTable *table, const char *path)
{
    GtSpecFileDesc desc;

    (void)table;
    gt_file_desc_load(&desc, path, 1);
    return GT_LOAD_P(u8, desc.buffer);
}
