/* GT PSP EBOOT 0x000D0FA8 - race_parameter_rolling_player_grid. */
#include "race.h"

s32 race_parameter_rolling_player_grid(const RaceParameterHandle *h)
{
    return (s32)GT_LOAD_P(RaceParameter, h->data)->rolling_player_grid;
}
