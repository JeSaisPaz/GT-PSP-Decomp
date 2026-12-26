/* GT PSP EBOOT 0x000D0CDC - race_parameter_grid_sort_type. */
#include "race.h"

s32 race_parameter_grid_sort_type(const RaceParameterHandle *h)
{
    return (s32)GT_LOAD_P(RaceParameter, h->data)->grid_sort_type;
}
