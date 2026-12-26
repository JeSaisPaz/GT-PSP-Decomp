/* GT PSP EBOOT 0x000b1d94 - jump thunk to 0x000b1d30 */
#include "c1_core.h"

extern void ext_000b1d30(void *);

void core_thunks_000b1d94(void *object1)
{
    ext_000b1d30(object1);
    return;
}
