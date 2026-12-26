/* GT PSP EBOOT 0x0018e1f0..0x0019ea64 - hand a named member's string to the owner and refresh the object.
 * Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef C2R3_NAMEREFRESH_H
#define C2R3_NAMEREFRESH_H
#include "../include/gt_types.h"

typedef struct R3RefreshOwner R3RefreshOwner;
typedef struct R3RefreshVtable R3RefreshVtable;
typedef struct R3RefreshObject R3RefreshObject;
typedef struct R3TextSlot { GT_PTR32(u8) text_00; u8 pad_04[8]; } R3TextSlot;
struct R3RefreshOwner {
    GT_PTR32(const R3RefreshVtable) vtable_00;
    u8 pad_04[0x34];
    GT_PTR32(R3RefreshObject) object_38;
};
typedef void (*GtFn_R3RefreshVtable_refresh_name)(R3RefreshOwner *, R3TextSlot *);
struct R3RefreshVtable {
    u8 pad_000[0x108];
    GT_FNPTR32(GtFn_R3RefreshVtable_refresh_name) refresh_name;
};
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R3TextSlot) == 12, "R3TextSlot size");
_Static_assert(offsetof(R3RefreshOwner, object_38) == 0x38, "R3RefreshOwner object_38");
_Static_assert(offsetof(R3RefreshVtable, refresh_name) == 0x108, "R3RefreshVtable refresh_name");
#endif

extern u8 r3_empty_string_rep_00570fd0[];
extern s32 r3_string_decrement_0035c804(u8 *text, s32 decrement);
extern void r3_string_dispose_0038142c(u8 *rep, u8 *scratch);
extern void r3_string_construct_00381eb8(GT_PTR32(u8) *out, const char *text, u8 *scratch);
extern void r3_refresh_acquire_00257a08(R3RefreshObject *object);
extern void r3_refresh_release_00257930(R3RefreshObject *object);
extern u32 r3_refresh_schedule_0038450c(R3RefreshOwner *self, const u8 *table,
                                         void (*callback)(R3RefreshOwner *self));
extern const char r3_refresh_name_004a0030[];
extern R3RefreshObject *r3_refresh_getter_001fb128(void);
extern const u8 r3_refresh_table_004f2f14[];
extern void r3_refresh_callback_0018e130(R3RefreshOwner *self);
u32 r3nr_0018e1f0_named_member_refresh(R3RefreshOwner *self);
extern const char r3_refresh_name_004a00a8[];
extern R3RefreshObject *r3_refresh_getter_00208f80(void);
extern const u8 r3_refresh_table_004f2f14[];
extern void r3_refresh_callback_0018f068(R3RefreshOwner *self);
u32 r3nr_0018ee7c_named_member_refresh(R3RefreshOwner *self);
extern const char r3_refresh_name_004a0bd4[];
extern R3RefreshObject *r3_refresh_getter_00208f80(void);
extern const u8 r3_refresh_table_004f2f14[];
extern void r3_refresh_callback_0019e9a4(R3RefreshOwner *self);
u32 r3nr_0019ea64_named_member_refresh(R3RefreshOwner *self);
#endif
