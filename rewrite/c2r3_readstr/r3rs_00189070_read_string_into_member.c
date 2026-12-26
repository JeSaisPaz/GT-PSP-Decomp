/* GT PSP EBOOT 0x00189070 - read the string property and pass its text slot to the MLocalizedText member. */
#include "c2r3_readstr.h"

void r3rs_00189070_read_string_into_member(R3LocalizedStringOwner *self, R3PropertyVisitor *visitor, float fvalue3)
{
    const R3PropertyVisitorVtable *table = GT_LOAD_P(const R3PropertyVisitorVtable, visitor->vtable);
    R3PropDescriptor descriptor;
    u8 scratch_a[4];
    u8 scratch_b[4];
    u8 *text = r3_empty_string_00570fdc;
    u8 *descriptor_text;
    u8 *name;
    R3LocalizedText *member;

    GT_STORE_P(descriptor.vtable , &r3_property_string_vtable_004c99d8);
    GT_STORE_P(descriptor.text , r3_empty_string_00570fdc);
    descriptor.tag = -1;
    GT_STORE_P(descriptor.field , &text);
    GT_LOAD_FN(GtFn_R3PropertyVisitorVtable_read, table->read)(visitor, &descriptor, table, fvalue3);
    descriptor_text = GT_LOAD_P(u8, descriptor.text);
    GT_STORE_P(descriptor.vtable , &r3_property_base_004c9990);
    if (descriptor_text - 12 != r3_empty_string_rep_00570fd0) {
        if (r3_string_decrement_0035c804(descriptor_text - 4, -1) <= 0)
            r3_string_dispose_0038142c(descriptor_text - 12, scratch_a);
    }
    member = GT_LOAD_P(R3LocalizedText, self->text_1e0);
    if (member == 0)
        r3_assert_fail_00257b7c(r3_localized_text_name_0049f9b4);
    r3_localized_text_assign_001c7fd4(member, (GT_PTR32(u8) *) &text);
    name = text;
    if (name - 12 != r3_empty_string_rep_00570fd0) {
        if (r3_string_decrement_0035c804(name - 4, -1) <= 0)
            r3_string_dispose_0038142c(name - 12, scratch_b);
    }
}
