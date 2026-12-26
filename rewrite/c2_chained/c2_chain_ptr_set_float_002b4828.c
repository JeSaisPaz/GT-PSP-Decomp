/* GT PSP EBOOT 0x002b4828 - store float through pointer member at +0x0 plus +0x290, return pointer. */
#include "c2_chained.h"

C2ChainPF_0290 *c2_chain_ptr_set_float_002b4828(float value, C2ChainO_0000_PF_0290 *self)
{
    C2ChainPF_0290 *p = GT_LOAD_P(C2ChainPF_0290, self->ptr);
    p->value = value;
    return p;
}
