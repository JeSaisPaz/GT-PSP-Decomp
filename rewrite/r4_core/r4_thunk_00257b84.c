/* GT PSP EBOOT 0x00257b84 - jump thunk to 0x00331254. */
#include "r4_core.h"

void r4_tgt_00331254(void *a0, void *a1, void *a2, void *a3);

void r4_thunk_00257b84(void *a0, void *a1, void *a2, void *a3)
{
    r4_tgt_00331254(a0, a1, a2, a3);
}
