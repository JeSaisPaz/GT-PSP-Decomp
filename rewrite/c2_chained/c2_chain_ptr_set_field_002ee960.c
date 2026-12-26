/* GT PSP EBOOT 0x002ee960 - store word through pointer member at +0x0 plus +0x3c, return pointer. */
#include "c2_chained.h"

C2ChainP32_003c *c2_chain_ptr_set_field_002ee960(C2ChainO_0000_P32_003c *self, u32 value)
{
    C2ChainP32_003c *p = GT_LOAD_P(C2ChainP32_003c, self->ptr);
    p->value = value;
    return p;
}
