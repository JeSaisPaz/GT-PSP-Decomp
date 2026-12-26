/* GT PSP EBOOT 0x0033bf90 - jump thunk to 0x0033b7cc. */
#include "c2_thunks.h"

void c2_thunk_0033bf90(void * p0, void * p1)
{
    c2_thunk_target_0033b7cc(p0, p1);
    return;
}
