/* GT PSP EBOOT 0x00217380 - jump thunk to 0x002c6970. */
#include "r4_core.h"

void r4_tgt_002c6970(void *a0, void *a1, void *a2, void *a3);

void r4_thunk_00217380(void *a0, void *a1, void *a2, void *a3)
{
    r4_tgt_002c6970(a0, a1, a2, a3);
    return;
}
