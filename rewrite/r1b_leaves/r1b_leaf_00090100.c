/* GT PSP EBOOT 0x00090100 - game condition record */
#include "r1b_leaves.h"

R1bGameConditionRecord *game_condition_record_00090100(R1bGameCondition *self)
{
    return &GT_LOAD_P(R1bGameConditionData, self->data)->record;
}
