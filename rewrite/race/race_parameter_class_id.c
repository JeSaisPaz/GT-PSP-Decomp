/* GT PSP EBOOT 0x000D1D44 - race_parameter_class_id. */
#include "race.h"

u32 race_parameter_class_id(const RaceParameterHandle *h)
{
    return be32_load(GT_LOAD_P(RaceParameter, h->data)->class_id);
}
