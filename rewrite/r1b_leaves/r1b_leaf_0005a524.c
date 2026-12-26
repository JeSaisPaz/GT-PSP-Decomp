/* GT PSP EBOOT 0x0005a524 - Organizer entry name */
#include "r1b_leaves.h"

char *organizer_entry_name(OrganizerHandle *self, u32 index)
{
    OrganizerEntry *entry = &GT_LOAD_P(OrganizerData, self->data)->entries[index];
    return entry->active ? entry->name : 0;
}
