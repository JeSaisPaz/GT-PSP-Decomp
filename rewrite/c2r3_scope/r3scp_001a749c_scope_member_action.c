/* GT PSP EBOOT 0x001a749c - open the scope, report a null object, and apply the getter value to member +0x14. */
#include "c2r3_scope.h"

u32 r3scp_001a749c_scope_member_action(u32 value1, void *object2)
{
  (void) value1;
    R3ScopeSlot slot;
    R3ScopeObject *object;
    R3ScopeMember *member;
    u32 value;

    r3_scope_open_001a7370(&slot, object2);
    object = GT_LOAD_P(R3ScopeObject, slot.object_00);
    if (object == 0)
        r3_scope_assert_00257b7c(r3_scope_message_004a10c4);
    member = GT_LOAD_P(R3ScopeMember, object->member_14);
    value = r3_scope_getter_00161418();
    r3_scope_action_00177b18(member, value);
    return r3_scope_release_002579ec(&slot);
}
