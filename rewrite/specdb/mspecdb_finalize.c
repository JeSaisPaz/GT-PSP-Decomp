/* GT PSP EBOOT 0x000363d4 - Tear down the global SpecDB singleton. */
#include "specdb.h"

void mspecdb_finalize(void)
{
    specdb_destroy_global();
}
