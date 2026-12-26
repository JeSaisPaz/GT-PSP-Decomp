/* GT PSP EBOOT 0x0019ea64 - pass the member name to the owner, refresh object +0x38, and schedule the callback. */
#include "c2r3_namerefresh.h"

u32 r3nr_0019ea64_named_member_refresh(R3RefreshOwner *self)
{
    R3TextSlot name_slot;
    R3RefreshObject *object;
    R3RefreshObject *old_object;
    const R3RefreshVtable *table = GT_LOAD_P(const R3RefreshVtable, self->vtable_00);
    u8 tag[4];
    u8 scratch[4];
    u8 *text GT_SLOT_INIT;

    r3_string_construct_00381eb8((GT_PTR32(u8) *) &text, r3_refresh_name_004a0bd4, tag);
    GT_STORE_P(name_slot.text_00 , text);
    GT_LOAD_FN(GtFn_R3RefreshVtable_refresh_name, table->refresh_name)(self, &name_slot);
    text = GT_LOAD_P(u8, name_slot.text_00);
    if (text - 12 != r3_empty_string_rep_00570fd0) {
        if (r3_string_decrement_0035c804(text - 4, -1) <= 0)
            r3_string_dispose_0038142c(text - 12, scratch);
    }
    object = r3_refresh_getter_00208f80();
    if (object != 0)
        r3_refresh_acquire_00257a08(object);
    old_object = GT_LOAD_P(R3RefreshObject, self->object_38);
    if (old_object != 0)
        r3_refresh_release_00257930(old_object);
    GT_STORE_P(self->object_38 , object);
    return r3_refresh_schedule_0038450c(self, r3_refresh_table_004f2f14, r3_refresh_callback_0019e9a4);
}
