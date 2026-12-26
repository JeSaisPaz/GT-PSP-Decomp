/* GT PSP EBOOT 0x001e94cc - jump thunk to 0x001e94c0. */
#include "r4_core.h"

u32 r4_tgt_001e94c0(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_001e94cc(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_001e94c0(a0, a1, a2, a3);
}
