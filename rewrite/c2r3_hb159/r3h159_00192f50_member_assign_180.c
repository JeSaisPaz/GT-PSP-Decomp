/* GT PSP EBOOT 0x00192f50 - assign the value held by `other` to member +0x180. */
#include "c2r3_hb159.h"
void *r3h159_00192f50_member_assign_180(R3Member180 *self, R3WordHolder *other)
{
    void *member = &self->member;
    void *other_address = other;
    if (member == other_address)
        return member;
    holder_assign_00257ad8(member, GT_LOAD_P(void, other->object_00));
    return member;
}
