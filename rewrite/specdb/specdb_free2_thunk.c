/* GT PSP EBOOT 0x00134e48 - Free thunk used by the SpecDB table destructors. */
#include "specdb.h"

void specdb_free2_thunk(void *ptr)
{
    gt_free(ptr);
}
