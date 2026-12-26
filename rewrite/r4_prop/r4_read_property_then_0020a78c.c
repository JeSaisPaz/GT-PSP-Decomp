/* GT PSP EBOOT 0x0020a78c - read a property and pass the value to the callback. */
#include "r4_prop.h"

void r4_tgt_002094b0(void *self, u32 value, const void *vtable, void *a3);

void r4_read_property_then_0020a78c(void *self, void *visitor, void *a2, void *a3, float fvalue5)
{
  (void) fvalue5;
    R4PropVisitor *vis = visitor;
    u32 value = r4p_read_property_t(r4_data_004c9978, 0, vis, a3);
    (void)a2;
    (void)r4_tgt_002094b0(self, value, GT_LOAD_P(const R4PropVtable, vis->vtable), a3);
}
