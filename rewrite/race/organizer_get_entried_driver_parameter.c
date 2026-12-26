/* GT PSP EBOOT 0x0005ACF4 - organizer_get_entried_driver_parameter. */
#include "race.h"

CarDriverParameterHandle *organizer_get_entried_driver_parameter(OrganizerHandle *h, u32 tag, s32 index)
{
    OrganizerEntryList *list = GT_LOAD_P(OrganizerEntryList, GT_LOAD_P(OrganizerData, h->data)->entry_list);
    CarDriverParameterCreated *entry;

    if (index < 0) {
        index = organizer_entry_find_by_tag_000f4a14(list, tag);
        if (index < 0)
            return 0;
    }
    entry = organizer_entry_lookup_000f4d0c(list, tag, index);
    if (entry == 0)
        return 0;
    return &entry->handle;
}
