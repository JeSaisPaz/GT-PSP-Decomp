/* GT PSP EBOOT 0x0008fd08 - clear gadget condition unit count */
#include "r1b_leaves.h"

R1bGadgetConditionData *gadget_condition_clear_count_0008fd08(R1bGadgetCondition *self)
{
    R1bGadgetConditionData *data = GT_LOAD_P(R1bGadgetConditionData, self->data);
    data->unit_count = 0;
    return data;
}
