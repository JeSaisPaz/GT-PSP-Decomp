/* GT PSP EBOOT 0x000D1968 - race_parameter_set_class_id. */
#include "race.h"

void race_parameter_set_class_id(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->class_id = be32_store(value);
}
