/* GT PSP EBOOT 0x00277db0 - word through pointer member at +0x18 plus +0x4. */
#include "c2_chained.h"

u32 c2_chain_ptr_field_get_00277db0(C2ChainO_0018_P32_0004 *self)
{
    return GT_LOAD_P(C2ChainP32_0004, self->ptr)->value;
}
