/* GT PSP EBOOT 0x001a7444 - open the scope, report a null object, and apply the getter value to member +0x14. */
#include "c2r3_scope.h"

u32 r3scp_001a7444_scope_member_action(u32 value1, void *object2)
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
    value = r3_scope_getter_001d1b30();
    r3_scope_action_00174d3c(member, value);
    return r3_scope_release_002579ec(&slot);
}
