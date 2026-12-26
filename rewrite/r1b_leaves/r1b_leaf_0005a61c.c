/* GT PSP EBOOT 0x0005a61c - Organizer entry driving slot id */
#include "r1b_leaves.h"

s32 organizer_entry_driving_slot_id(OrganizerHandle *self, u32 index)
{
    OrganizerEntry *entry = &GT_LOAD_P(OrganizerData, self->data)->entries[index];
    s32 slot = entry->driver_lookup[entry->driver_index];
    return slot == -1 ? (s32)index : slot;
}
