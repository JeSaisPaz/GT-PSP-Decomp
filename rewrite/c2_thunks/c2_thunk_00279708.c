/* GT PSP EBOOT 0x00279708 - jump thunk to 0x002795fc. */
#include "c2_thunks.h"

u32 c2_thunk_00279708(u32 p0, void * p1, u32 p2)
{
    return c2_thunk_target_002795fc(p0, p1, p2);
}
