/* GT PSP EBOOT 0x002ed28c - store word through pointer member at +0x4 plus +0x2b8, return pointer. */
#include "c2_chained.h"

C2ChainP32_02b8 *c2_chain_ptr_set_field_002ed28c(C2ChainO_0004_P32_02b8 *self, u32 value)
{
    C2ChainP32_02b8 *p = GT_LOAD_P(C2ChainP32_02b8, self->ptr);
    p->value = value;
    return p;
}
