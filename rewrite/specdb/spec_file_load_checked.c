/* GT PSP EBOOT 0x00135044 - Load a file into a caller-provided buffer if it exists and fits;
 * returns the buffer pointer, or NULL on failure. */
#include "specdb.h"

void *spec_file_load_checked(void *self, const char *path, u8 *buffer, u32 size)
{
    GtSpecFileDesc desc;

    (void)self;
    gt_file_desc_stat(&desc, path);
    if (desc.field_14 != 0)
        return NULL;
    if (size < desc.size)
        return NULL;
    gt_file_desc_load_range(&desc, path, buffer, size, 1);
    return buffer;
}
