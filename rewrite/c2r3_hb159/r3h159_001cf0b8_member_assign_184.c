/* GT PSP EBOOT 0x001cf0b8 - assign the value held by `other` to member +0x184. */
#include "c2r3_hb159.h"
void *r3h159_001cf0b8_member_assign_184(R3Member184 *self, R3WordHolder *other)
{
    void *member = &self->member;
    void *other_address = other;
    if (member == other_address)
        return member;
    holder_assign_00257ad8(member, GT_LOAD_P(void, other->object_00));
    return member;
}
