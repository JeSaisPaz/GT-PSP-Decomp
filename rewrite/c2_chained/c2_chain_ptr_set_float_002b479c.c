/* GT PSP EBOOT 0x002b479c - store float through pointer member at +0x0 plus +0x254, return pointer. */
#include "c2_chained.h"

C2ChainPF_0254 *c2_chain_ptr_set_float_002b479c(float value, C2ChainO_0000_PF_0254 *self)
{
    C2ChainPF_0254 *p = GT_LOAD_P(C2ChainPF_0254, self->ptr);
    p->value = value;
    return p;
}
