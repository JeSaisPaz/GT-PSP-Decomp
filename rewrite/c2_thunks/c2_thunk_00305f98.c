/* GT PSP EBOOT 0x00305f98 - jump thunk to 0x00305264. */
#include "c2_thunks.h"

void c2_thunk_00305f98(void * p0)
{
    c2_thunk_target_00305264(p0);
    return;
}
