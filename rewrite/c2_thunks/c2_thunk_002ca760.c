/* GT PSP EBOOT 0x002ca760 - jump thunk to 0x002ca6e0. */
#include "c2_thunks.h"

void c2_thunk_002ca760(u32 p0)
{
    c2_thunk_target_002ca6e0(p0);
    return;
}
