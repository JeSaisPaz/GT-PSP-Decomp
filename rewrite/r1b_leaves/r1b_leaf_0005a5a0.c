/* GT PSP EBOOT 0x0005a5a0 - Organizer entry driver index */
#include "r1b_leaves.h"

s32 organizer_entry_driver_index(OrganizerHandle *self, u32 index)
{
    return GT_LOAD_P(OrganizerData, self->data)->entries[index].driver_index;
}
