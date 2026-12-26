/* GT PSP EBOOT 0x00134dc8 - Load a file by path into a GtSpecFileDesc (allocating its buffer). */
#include "specdb.h"

GtSpecFileDesc *gtdb_file_desc_path(GtSpecFileDesc *desc, const char *path)
{
    GtSpecFileDesc tmp;

    gt_file_desc_load(&tmp, path, 1);
    *desc = tmp;
    return desc;
}
