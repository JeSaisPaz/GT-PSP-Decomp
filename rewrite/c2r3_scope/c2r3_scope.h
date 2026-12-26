/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
/* GT PSP EBOOT 0x001a7444..0x001a74f4 - open the render context scope, fetch its member value, and run the action. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_SCOPE_H
#define C2R3_SCOPE_H
#include "../include/gt_types.h"

typedef struct R3ScopeObject R3ScopeObject;
typedef struct R3ScopeMember R3ScopeMember;
struct R3ScopeObject {
    u8 pad_000[0x14];
    GT_PTR32(R3ScopeMember) member_14;
};
typedef struct R3ScopeSlot { GT_PTR32(R3ScopeObject) object_00; u8 pad_04[12]; } R3ScopeSlot;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3ScopeObject, member_14) == 0x14, "R3ScopeObject member_14");
_Static_assert(sizeof(R3ScopeSlot) == 16, "R3ScopeSlot size");
#endif
extern void r3_scope_open_001a7370(R3ScopeSlot *slot, void *);
extern void r3_scope_assert_00257b7c(const char *message);
extern u32 r3_scope_release_002579ec(R3ScopeSlot *slot);
extern const char r3_scope_message_004a10c4[];
extern u32 r3_scope_getter_001d1b30(void);
extern void r3_scope_action_00174d3c(R3ScopeMember *member, u32 value);
u32 r3scp_001a7444_scope_member_action(u32 value1, void *object2);
extern const char r3_scope_message_004a10c4[];
extern u32 r3_scope_getter_00161418(void);
extern void r3_scope_action_00177b18(R3ScopeMember *member, u32 value);
u32 r3scp_001a749c_scope_member_action(u32 value1, void *object2);
extern const char r3_scope_message_004a10c4[];
extern u32 r3_scope_getter_00161418(void);
extern void r3_scope_action_00174d3c(R3ScopeMember *member, u32 value);
u32 r3scp_001a74f4_scope_member_action(u32 value1, void *object2);

#endif
