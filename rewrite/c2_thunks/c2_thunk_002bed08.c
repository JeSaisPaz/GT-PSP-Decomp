/* GT PSP EBOOT 0x002bed08 - jump thunk to 0x002becdc. */
#include "c2_thunks.h"

void c2_thunk_002bed08(void * p0)
{
    c2_thunk_target_002becdc(p0);
    return;
}
