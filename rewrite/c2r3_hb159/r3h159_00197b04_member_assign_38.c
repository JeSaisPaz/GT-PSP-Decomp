/* GT PSP EBOOT 0x00197b04 - assign the value held by `other` to member +0x38. */
#include "c2r3_hb159.h"
void r3h159_00197b04_member_assign_38(R3Member38 *self, R3WordHolder *other)
{
    void *member = &self->member;
    void *other_address = other;
    if (member != other_address)
        holder_assign_00257ad8(member, GT_LOAD_P(void, other->object_00));
}
