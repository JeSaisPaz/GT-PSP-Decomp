/* GT PSP EBOOT 0x0024f080 - jump thunk to 0x0024f074. */
#include "r4_core.h"

u32 r4_tgt_0024f074(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0024f080(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0024f074(a0, a1, a2, a3);
}
