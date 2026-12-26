/* GT PSP EBOOT 0x00150AEC - pick a table row by owner+0x6C4 thresholds and copy four words into +0x77C. */
#include "r3_batch.h"

void batch_00150aec_table_state_update(R3CarHolder *self)
{
    R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->car);
    float value = object->value_6C4;
    u32 state;
    const R3DriveModeRow *row;
    if (r3b_data_004ef34c[4].threshold_00 <= value)
        object->state_778 = 4u;
    else if (r3b_data_004ef34c[2].threshold_00 <= value)
        object->state_778 = 2u;
    else
        object->state_778 = 0u;
    state = object->state_778;
    object->byte_779 = 0u;
    row = &r3b_data_004ef34c[state];
    object->word_77C = row->word_08;
    object->word_780 = row->word_0C;
    object->word_784 = row->word_14;
    object->word_788 = row->word_18;
}
