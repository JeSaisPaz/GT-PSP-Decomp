/* GT PSP EBOOT 0x001ceea8 - assign the value held by `other` to member +0x17c. */
#include "c2r3_hb159.h"
void *r3h159_001ceea8_member_assign_17c(R3Member17c *self, R3WordHolder *other)
{
    void *member = &self->member;
    void *other_address = other;
    if (member == other_address)
        return member;
    holder_assign_00257ad8(member, GT_LOAD_P(void, other->object_00));
    return member;
}
