/* GT PSP EBOOT 0x000D0D48 - race_parameter_set_grid_list. */
#include "race.h"

void race_parameter_set_grid_list(RaceParameterHandle *h, const u16 *slots)
{
    u32 i;
    GT_LOAD_P(RaceParameter, h->data)->has_grid_list = 1;
    for (i = 0; i < 4; i++)
        GT_LOAD_P(RaceParameter, h->data)->grid_list[i] = slots[i];
}
