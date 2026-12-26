/* GT PSP EBOOT 0x0020809c - jump thunk to 0x00208060. */
#include "r4_core.h"

u32 r4_tgt_00208060(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0020809c(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00208060(a0, a1, a2, a3);
}
