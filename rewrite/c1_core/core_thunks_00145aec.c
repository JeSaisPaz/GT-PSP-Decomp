/* GT PSP EBOOT 0x00145aec - jump thunk to 0x00145ac4 */
#include "c1_core.h"

extern void ext_00145ac4(void *);

void core_thunks_00145aec(void *object1)
{
    ext_00145ac4(object1);
    return;
}
