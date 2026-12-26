/* GT PSP EBOOT 0x002b4840 - store float through pointer member at +0x0 plus +0x298, return pointer. */
#include "c2_chained.h"

C2ChainPF_0298 *c2_chain_ptr_set_float_002b4840(float value, C2ChainO_0000_PF_0298 *self)
{
    C2ChainPF_0298 *p = GT_LOAD_P(C2ChainPF_0298, self->ptr);
    p->value = value;
    return p;
}
