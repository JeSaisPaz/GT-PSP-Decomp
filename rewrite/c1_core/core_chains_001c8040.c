/* GT PSP EBOOT 0x001c8040 - call 0x001c7fe4 and return this */
#include "c1_core.h"

extern void ext_001c7fe4(void *, u32, u32, u32);

void * core_chains_001c8040(void *self, u32 a1, u32 a2, u32 a3)
{
    ext_001c7fe4(self, a1, a2, a3);
    return self;
}
