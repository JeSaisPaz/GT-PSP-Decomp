/* GT PSP EBOOT 0x00272abc - jump thunk to 0x00257a78. */
#include "c2_thunks.h"

u32 c2_thunk_00272abc(void * p0, void * p1)
{
    return c2_thunk_target_00257a78(p0, p1);
}
