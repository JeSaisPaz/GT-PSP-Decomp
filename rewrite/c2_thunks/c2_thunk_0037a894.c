/* GT PSP EBOOT 0x0037a894 - jump thunk to 0x0037380c. */
#include "c2_thunks.h"

u32 c2_thunk_0037a894(u32 p0, u32 p1, u32 p2)
{
    return c2_thunk_target_0037380c(p0, p1, p2);
}
