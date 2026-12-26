/* GT PSP EBOOT 0x0034a9cc - jump thunk to 0x0034a994. */
#include "c2_thunks.h"

void c2_thunk_0034a9cc(void * p0, void * p1, void * p2)
{
    c2_thunk_target_0034a994(p0, p1, p2);
    return;
}
