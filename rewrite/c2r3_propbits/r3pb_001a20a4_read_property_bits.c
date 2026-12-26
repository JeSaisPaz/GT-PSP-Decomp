/* GT PSP EBOOT 0x001a20a4 - read the byte property into bits 8.. of the flag word at +0x138. */
#include "c2r3_propbits.h"

void r3pb_001a20a4_read_property_bits(R3FlagOwner *self, R3PropertyVisitor *visitor, float fvalue3)
{
    const R3PropertyVisitorVtable *table = GT_LOAD_P(const R3PropertyVisitorVtable, visitor->vtable);
    R3PropDescriptor descriptor;
    u8 scratch[4];
    u8 value;
    u8 *name;
    u32 flags;

    GT_STORE_P(descriptor.vtable , &r3_property_vtable_004c99c0);
    GT_STORE_P(descriptor.text , r3_empty_string_00570fdc);
    descriptor.tag = -1;
    GT_STORE_P(descriptor.field , &value);
    GT_LOAD_FN(GtFn_R3PropertyVisitorVtable_read, table->read)(visitor, &descriptor, table, fvalue3);
    name = GT_LOAD_P(u8, descriptor.text);
    GT_STORE_P(descriptor.vtable , &r3_property_base_004c9990);
    if (name - 12 != r3_empty_string_rep_00570fd0) {
        if (r3_string_decrement_0035c804(name - 4, -1) <= 0)
            r3_string_dispose_0038142c(name - 12, scratch);
    }
    flags = self->flags_138;
    self->flags_138 = (flags & ~((u32)1u << 8)) |
                            ((((u32)value & 1u) << 8));
}
