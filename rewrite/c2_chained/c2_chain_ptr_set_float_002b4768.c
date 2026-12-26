/* GT PSP EBOOT 0x002b4768 - store float through pointer member at +0x0 plus +0x260, return pointer. */
#include "c2_chained.h"

C2ChainPF_0260 *c2_chain_ptr_set_float_002b4768(float value, C2ChainO_0000_PF_0260 *self)
{
    C2ChainPF_0260 *p = GT_LOAD_P(C2ChainPF_0260, self->ptr);
    p->value = value;
    return p;
}
