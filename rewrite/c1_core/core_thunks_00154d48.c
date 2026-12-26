/* GT PSP EBOOT 0x00154d48 - jump thunk to 0x001553dc */
#include "c1_core.h"

extern void ext_001553dc(void *, s32);

void core_thunks_00154d48(void *object1, u32 value2)
{
    ext_001553dc(object1, value2);
    return;
}
