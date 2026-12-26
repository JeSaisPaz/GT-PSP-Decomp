/* GT PSP EBOOT 0x000900f4 - set game condition field +0 */
#include "r1b_leaves.h"

R1bGameConditionData *game_condition_set_field0_000900f4(R1bGameCondition *self, u32 value)
{
    R1bGameConditionData *data = GT_LOAD_P(R1bGameConditionData, self->data);
    data->field_00 = value;
    return data;
}
