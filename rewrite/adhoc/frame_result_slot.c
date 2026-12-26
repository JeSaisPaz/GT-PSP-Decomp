/* GT PSP EBOOT 0x0025d5c4 - return the frame result holder slot. */
#include "adhoc.h"

void *adhoc_frame_result_slot(GtAdhocThread *f)
{
    return (void *)&f->result;
}
