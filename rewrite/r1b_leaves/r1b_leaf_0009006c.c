/* GT PSP EBOOT 0x0009006c - clear game condition fields */
#include "r1b_leaves.h"

R1bGameConditionData *game_condition_clear_0009006c(R1bGameCondition *self)
{
    R1bGameConditionData *data = GT_LOAD_P(R1bGameConditionData, self->data);
    data->word_20 = 0;
    data->field_00 = 0;
    data->record.kind = 0;
    data->record.values[0] = 0;
    data->record.values[1] = 0;
    data->record.values[2] = 0;
    data->state.kind = 0;
    data->state.value = 0;
    data->flags = 0;
    return data;
}
