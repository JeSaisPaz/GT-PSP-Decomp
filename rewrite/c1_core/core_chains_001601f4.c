/* GT PSP EBOOT 0x001601f4 - call 0x001601dc and return this */
#include "c1_core.h"

extern void ext_001601dc(void *, u32, u32, u32);

void * core_chains_001601f4(void *self, u32 a1, u32 a2, u32 a3)
{
    ext_001601dc(self, a1, a2, a3);
    return self;
}
