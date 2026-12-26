/* GT PSP EBOOT 0x001280b8 - jump thunk to 0x00128034 */
#include "c1_core.h"

extern void ext_00128034(void *);

void core_thunks_001280b8(void *object1)
{
    ext_00128034(object1);
    return;
}
