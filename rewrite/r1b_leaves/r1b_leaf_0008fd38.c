/* GT PSP EBOOT 0x0008fd38 - gadget condition unit at index */
#include "r1b_leaves.h"

R1bGadgetUnit *gadget_condition_unit_at_0008fd38(R1bGadgetCondition *self, u32 index)
{
    return &GT_LOAD_P(R1bGadgetUnit, GT_LOAD_P(R1bGadgetConditionData, self->data)->units)[index];
}
