/* GT PSP EBOOT 0x000D0FB4 - race_parameter_set_rolling_player_grid. */
#include "race.h"

void race_parameter_set_rolling_player_grid(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->rolling_player_grid = (s8)(value & 0xFFu);
}
