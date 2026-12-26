/* GT PSP EBOOT 0x00202e50 - jump thunk to 0x00202e14. */
#include "r4_core.h"

u32 r4_tgt_00202e14(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_00202e50(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00202e14(a0, a1, a2, a3);
}
