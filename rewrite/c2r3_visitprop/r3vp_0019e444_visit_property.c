/* GT PSP EBOOT 0x0019e444 - hand the property property member at +0xa8 to the visitor's virtual slot +8. */
#include "c2r3_visitprop.h"

void r3vp_0019e444_visit_property(R3PropOwner *self, R3PropertyVisitor *visitor, float fvalue3)
{
    const R3PropertyVisitorVtable *table = GT_LOAD_P(const R3PropertyVisitorVtable, visitor->vtable);
    R3PropDescriptor descriptor;
    u8 scratch[4];
    u8 *name;

    GT_STORE_P(descriptor.vtable , &r3_property_vtable_004ca700);
    GT_STORE_P(descriptor.text , r3_empty_string_00570fdc);
    descriptor.tag = -1;
    GT_STORE_P(descriptor.field , &self->field_0a8);
    GT_LOAD_FN(GtFn_R3PropertyVisitorVtable_visit, table->visit)(visitor, &descriptor, &self->field_0a8, table, fvalue3);
    name = GT_LOAD_P(u8, descriptor.text);
    GT_STORE_P(descriptor.vtable , &r3_property_base_004c9990);
    if (name - 12 != r3_empty_string_rep_00570fd0) {
        if (r3_string_decrement_0035c804(name - 4, -1) <= 0)
            r3_string_dispose_0038142c(name - 12, scratch);
    }
}
