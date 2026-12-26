/* GT PSP EBOOT 0x00133b04 - Free thunk. */
#include "specdb.h"

void specdb_free_thunk(void *ptr)
{
    gt_free(ptr);
}
