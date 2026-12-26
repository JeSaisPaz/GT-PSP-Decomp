/* GT PSP EBOOT 0x0025d5dc - jump thunk to 0x0025d578. */
#include "r4_core.h"

u32 r4_tgt_0025d578(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_0025d5dc(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_0025d578(a0, a1, a2, a3);
}
