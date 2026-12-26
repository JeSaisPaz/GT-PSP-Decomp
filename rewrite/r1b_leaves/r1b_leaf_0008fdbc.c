/* GT PSP EBOOT 0x0008fdbc - gadget condition serialized size */
#include "r1b_leaves.h"

u32 gadget_condition_serialized_size_0008fdbc(R1bGadgetCondition *self)
{
    return ((u32)GT_LOAD_P(R1bGadgetConditionData, self->data)->unit_count << 5) + 4u;
}
