/* GT PSP EBOOT 0x002bf0ac - jump thunk to 0x002bf030. */
#include "c2_thunks.h"

void *c2_thunk_002bf0ac(void * p0)
{
    return c2_thunk_target_002bf030(p0);
}
