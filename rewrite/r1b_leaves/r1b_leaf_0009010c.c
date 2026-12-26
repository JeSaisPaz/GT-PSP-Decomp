/* GT PSP EBOOT 0x0009010c - game condition record (read/write accessor) */
#include "r1b_leaves.h"

R1bGameConditionRecord *game_condition_record_rw_0009010c(R1bGameCondition *self)
{
    return &GT_LOAD_P(R1bGameConditionData, self->data)->record;
}
