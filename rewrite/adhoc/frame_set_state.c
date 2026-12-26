/* GT PSP EBOOT 0x0025d5d4 - set the frame state word. */
#include "adhoc.h"

void adhoc_frame_set_state(GtAdhocThread *f, u32 state)
{
    f->state = state;
}
