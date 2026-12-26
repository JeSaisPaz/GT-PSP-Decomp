/* GT PSP EBOOT 0x002ed1a0 - store word through pointer member at +0x4 plus +0x320, return pointer. */
#include "c2_chained.h"

C2ChainP32_0320 *c2_chain_ptr_set_field_002ed1a0(C2ChainO_0004_P32_0320 *self, u32 value)
{
    C2ChainP32_0320 *p = GT_LOAD_P(C2ChainP32_0320, self->ptr);
    p->value = value;
    return p;
}
