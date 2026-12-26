/* GT PSP EBOOT 0x0005C058 - organizer_start_game_object_loop. */
#include "race.h"

void organizer_start_game_object_loop(OrganizerHandle *h)
{
    OrganizerData *data = GT_LOAD_P(OrganizerData, h->data);
    GT_LOAD_FN(GtFn_OrganizerVtbl_start_game_object_loop, GT_LOAD_P(const OrganizerVtbl, data->vtbl)->start_game_object_loop)(data);
}
