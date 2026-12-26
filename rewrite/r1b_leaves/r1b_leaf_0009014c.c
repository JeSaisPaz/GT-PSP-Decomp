/* GT PSP EBOOT 0x0009014c - game condition state */
#include "r1b_leaves.h"

R1bGameConditionState *game_condition_state_0009014c(R1bGameCondition *self)
{
    return &GT_LOAD_P(R1bGameConditionData, self->data)->state;
}
