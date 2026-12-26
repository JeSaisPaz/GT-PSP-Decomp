/* GT PSP EBOOT 0x002ee948 - store word through pointer member at +0x0 plus +0x38, return pointer. */
#include "c2_chained.h"

C2ChainP32_0038 *c2_chain_ptr_set_field_002ee948(C2ChainO_0000_P32_0038 *self, u32 value)
{
    C2ChainP32_0038 *p = GT_LOAD_P(C2ChainP32_0038, self->ptr);
    p->value = value;
    return p;
}
