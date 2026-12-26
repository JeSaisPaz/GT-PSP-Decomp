/* GT PSP EBOOT 0x000eb51c - jump thunk to 0x000eb448 */
#include "c1_core.h"

extern void ext_000eb448(void *);

void core_thunks_000eb51c(void *object1)
{
    ext_000eb448(object1);
    return;
}
