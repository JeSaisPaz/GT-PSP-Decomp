/* GT PSP EBOOT 0x000017a8 - jump thunk to 0x00249508 */
#include "c1_core.h"

extern void ext_00249508(void);

void core_thunks_000017a8(void)
{
    ext_00249508();
    return;
}
