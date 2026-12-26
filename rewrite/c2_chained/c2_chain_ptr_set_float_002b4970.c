/* GT PSP EBOOT 0x002b4970 - store float through pointer member at +0x0 plus +0x244, return pointer. */
#include "c2_chained.h"

C2ChainPF_0244 *c2_chain_ptr_set_float_002b4970(float value, C2ChainO_0000_PF_0244 *self)
{
    C2ChainPF_0244 *p = GT_LOAD_P(C2ChainPF_0244, self->ptr);
    p->value = value;
    return p;
}
