/* GT PSP EBOOT 0x003b48ec - jump thunk to 0x003b48fc. */
#include "c2_thunks.h"

void c2_thunk_003b48ec(void * p0, void * p1, void * p2)
{
    c2_thunk_target_003b48fc(p0, p1, p2);
    return;
}
