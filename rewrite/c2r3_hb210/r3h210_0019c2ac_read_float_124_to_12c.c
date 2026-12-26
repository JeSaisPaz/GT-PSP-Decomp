/* GT PSP EBOOT 0x0019c2ac - read float 124 to 12c. */
#include "c2r3_hb210.h"
void r3h210_0019c2ac_read_float_124_to_12c(R3Hb210Field124Owner *self, R3Hb210FieldVisitor *visitor, float fvalue3)
{
    R3Hb210Descriptor descriptor;
    u8 scratch[4];
    u8 *name;

    GT_STORE_P(descriptor.vtable , &r3_hb210_prop_vtable_004c99f0);
    GT_STORE_P(descriptor.text , r3_hb210_empty_string_00570fdc);
    descriptor.tag = -1;
    GT_STORE_P(descriptor.field , &self->f_124);
    GT_LOAD_FN(GtFn_R3Hb210FieldVisitorVtable_visit, GT_LOAD_P(const R3Hb210FieldVisitorVtable, visitor->vtable_000)->visit)(visitor, &descriptor, &self->f_124, GT_LOAD_P(const R3Hb210FieldVisitorVtable, visitor->vtable_000), fvalue3);
    name = GT_LOAD_P(u8, descriptor.text);
    GT_STORE_P(descriptor.vtable , &r3_hb210_prop_base_004c9990);
    if (name - 12 != r3_hb210_empty_rep_00570fd0) {
        if (r3_hb210_string_decrement_0035c804(name - 4, -1) <= 0)
            r3_hb210_string_dispose_0038142c(name - 12, scratch);
    }
    self->f_12c = self->f_124;
}
