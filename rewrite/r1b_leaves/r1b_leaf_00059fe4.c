/* GT PSP EBOOT 0x00059fe4 - Organizer set entry reset flag */
#include "r1b_leaves.h"

u32 organizer_set_entry_reset_flag(OrganizerData *self, u32 entry)
{
    self->entry_reset_flag[entry] = 1;
    return 1u;
}
