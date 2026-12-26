/* GT PSP EBOOT 0x0005a54c - Organizer entry country code */
#include "r1b_leaves.h"

u8 *organizer_entry_code(OrganizerHandle *self, u32 index)
{
    OrganizerEntry *entry = &GT_LOAD_P(OrganizerData, self->data)->entries[index];
    return entry->active ? entry->code : 0;
}
