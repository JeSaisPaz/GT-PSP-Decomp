/* GT PSP EBOOT 0x002550cc - jump thunk to 0x00257a78. */
#include "r4_core.h"

u32 r4_tgt_00257a78(void *a0, void *a1, void *a2, void *a3);

u32 r4_thunk_002550cc(void *a0, void *a1, void *a2, void *a3)
{
    return r4_tgt_00257a78(a0, a1, a2, a3);
}
