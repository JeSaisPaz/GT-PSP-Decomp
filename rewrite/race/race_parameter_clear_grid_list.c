/* GT PSP EBOOT 0x000D19B8 - race_parameter_clear_grid_list. */
#include "race.h"

void race_parameter_clear_grid_list(RaceParameterHandle *h)
{
    u32 i;
    GT_LOAD_P(RaceParameter, h->data)->has_grid_list = 0;
    for (i = 0; i < 4; i++)
        GT_LOAD_P(RaceParameter, h->data)->grid_list[i] = 0xFFFFu;
}
