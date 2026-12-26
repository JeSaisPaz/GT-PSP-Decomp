/* GT PSP EBOOT 0x001a1f94 - read a string property and look it up in the string table at +0x120. */
#include "c2r3_props.h"
void r3pr_001a1f94_visit_string(R3PropsLookupOwner *self, R3PropsTextVisitor *visitor, float fvalue3)
{
    const R3PropsTextVisitorVtable *table = GT_LOAD_P(const R3PropsTextVisitorVtable, visitor->vtable);
    R3PropsPropDescriptor descriptor;
    R3PropsTextSlot text_slot;
    R3PropsLookupContext map;
    u8 scratch_a[4];
    u8 scratch_b[4];
    u8 *name;

    GT_STORE_P(text_slot.text_00 , r3_props_empty_string_00570fdc);
    GT_STORE_P(descriptor.vtable , &r3_props_prop_string_vtable_004c99d8);
    GT_STORE_P(descriptor.text , r3_props_empty_string_00570fdc);
    descriptor.tag = -1;
    GT_STORE_P(descriptor.field , &text_slot.text_00);
    GT_LOAD_FN(GtFn_R3PropsTextVisitorVtable_read, table->read)(visitor, &descriptor, r3_props_empty_string_00570fdc, table, fvalue3);
    name = GT_LOAD_P(u8, descriptor.text);
    GT_STORE_P(descriptor.vtable , &r3_props_prop_base_vtable_004c9990);
    if (name - 12 != r3_props_empty_rep_00570fd0) {
        if (r3_props_string_decrement_0035c804(name - 4, -1) <= 0)
            r3_props_string_dispose_0038142c(name - 12, scratch_a);
    }
    r3_props_lookup_init_0031c920(&map, r3_props_string_table_0048855c);
    GT_STORE_P(self->object_120 , r3_props_lookup_find_0031ca54(&map, GT_LOAD_P(u8, text_slot.text_00), 0u));
    name = GT_LOAD_P(u8, text_slot.text_00);
    if (name - 12 != r3_props_empty_rep_00570fd0) {
        if (r3_props_string_decrement_0035c804(name - 4, -1) <= 0)
            r3_props_string_dispose_0038142c(name - 12, scratch_b);
    }
}
