/* GT PSP EBOOT 0x00057D3C - race_operator_build_race. */
#include "race.h"

u32 race_operator_build_race(RaceOperatorHandle *h)
{
    RaceOperatorData *data = GT_LOAD_P(RaceOperatorData, h->data);
    void *extra = data->has_race_build ? GT_LOAD_P(void, data->race_build_parameter) : 0;
    u32 result;

    race_operator_lock_003304e0(&h->lock);
    result = race_operator_build_race_util_0005db20(GT_LOAD_P(struct OrganizerHandle, h->organizer), GT_LOAD_P(RaceParameterHandle, data->race_parameter),
                                                    GT_LOAD_P(void, data->game_condition), GT_LOAD_P(void, data->gadget_condition),
                                                    extra);
    race_operator_unlock_0033057c(&h->lock);
    return result;
}
