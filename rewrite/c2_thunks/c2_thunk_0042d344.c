/* GT PSP EBOOT 0x0042d344 - jump thunk to 0x0029db84. */
#include "c2_thunks.h"

void c2_thunk_0042d344(void * p0, void * p1)
{
    c2_thunk_target_0029db84(p0, p1);
    return;
}
