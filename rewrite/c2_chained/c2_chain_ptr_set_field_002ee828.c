/* GT PSP EBOOT 0x002ee828 - store word through pointer member at +0x0 plus +0x10, return pointer. */
#include "c2_chained.h"

C2ChainP32_0010 *c2_chain_ptr_set_field_002ee828(C2ChainO_0000_P32_0010 *self, u32 value)
{
    C2ChainP32_0010 *p = GT_LOAD_P(C2ChainP32_0010, self->ptr);
    p->value = value;
    return p;
}
