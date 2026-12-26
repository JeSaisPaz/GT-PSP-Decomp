/* GT PSP EBOOT 0x001323fc - Return the global SpecDB singleton pointer. */
#include "specdb.h"

GtSpecDb *specdb_get_global(void)
{
    return GT_LOAD_P(GtSpecDb, specdb_singleton_004ee98c);
}
