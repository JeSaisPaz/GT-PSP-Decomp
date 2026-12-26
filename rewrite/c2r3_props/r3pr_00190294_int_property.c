/* GT PSP EBOOT 0x00190294 - read the int property into +0x134. */
#include "c2r3_props.h"
void r3pr_00190294_int_property(R3PropsIntOwner *self, R3PropsVisitor *visitor, float fvalue3)
{
    const R3PropsVisitorVtable *table = GT_LOAD_P(const R3PropsVisitorVtable, visitor->vtable);
    R3PropsPropDescriptor descriptor;
    u8 scratch[4];
    u32 value;
    u8 *name;

    GT_STORE_P(descriptor.vtable , &r3_props_prop_int_vtable_004c9978);
    GT_STORE_P(descriptor.text , r3_props_empty_string_00570fdc);
    descriptor.tag = -1;
    GT_STORE_P(descriptor.field , &value);
    GT_LOAD_FN(GtFn_R3PropsVisitorVtable_read, table->read)(visitor, &descriptor, table, fvalue3);
    name = GT_LOAD_P(u8, descriptor.text);
    GT_STORE_P(descriptor.vtable , &r3_props_prop_base_vtable_004c9990);
    if (name - 12 != r3_props_empty_rep_00570fd0) {
        if (r3_props_string_decrement_0035c804(name - 4, -1) <= 0)
            r3_props_string_dispose_0038142c(name - 12, scratch);
    }
    self->value_134 = value;
}
