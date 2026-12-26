/* GT PSP EBOOT 0x000D0CD0 - race_parameter_set_grid_sort_type. */
#include "race.h"

void race_parameter_set_grid_sort_type(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->grid_sort_type = (s8)(value & 0xFFu);
}
