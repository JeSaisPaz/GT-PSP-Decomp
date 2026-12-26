/* GT PSP EBOOT 0x0005BC4C - organizer_enter_course. */
#include "race.h"

void organizer_enter_course(OrganizerHandle *h)
{
    OrganizerData *data = GT_LOAD_P(OrganizerData, h->data);
    u32 mode;

    organizer_enter_course_00062918(data);
    race_state_enter_course_000d2e58(GT_LOAD_P(RaceState, data->race_state));
    mode = race_state_course_effect_000d1eac(&GT_LOAD_P(RaceState, data->race_state)->race_parameter);
    course_gadget_set_mode_000ee7f8(data->course_gadget_45a4, mode);
}
