/* GT PSP EBOOT 0x0009017c - game condition flags */
#include "r1b_leaves.h"

u32 *game_condition_flags_0009017c(R1bGameCondition *self)
{
    return &GT_LOAD_P(R1bGameConditionData, self->data)->flags;
}
