/* GT PSP EBOOT 0x002d3334 - jump thunk to 0x002d3314. */
#include "c2_thunks.h"

void c2_thunk_002d3334(void * p0)
{
    c2_thunk_target_002d3314(p0);
    return;
}
