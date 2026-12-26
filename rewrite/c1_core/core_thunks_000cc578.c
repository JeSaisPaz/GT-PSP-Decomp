/* GT PSP EBOOT 0x000cc578 - jump thunk to 0x000cc514 */
#include "c1_core.h"

extern void ext_000cc514(void *);

void core_thunks_000cc578(void *object1)
{
    ext_000cc514(object1);
    return;
}
