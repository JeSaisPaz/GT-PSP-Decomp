/* GT PSP EBOOT 0x00057B9C - race_operator_set_organizer. */
#include "race.h"

void race_operator_set_organizer(RaceOperatorHandle *h, OrganizerHandle *organizer)
{
    GT_STORE_P(h->organizer , organizer);
    organizer_set_organizer_0005a424(organizer, GT_LOAD_P(RaceOperatorData, h->data));
}
