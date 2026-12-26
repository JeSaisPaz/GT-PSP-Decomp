/* GT PSP EBOOT 0x002b4810 - store float through pointer member at +0x0 plus +0x28c, return pointer. */
#include "c2_chained.h"

C2ChainPF_028c *c2_chain_ptr_set_float_002b4810(float value, C2ChainO_0000_PF_028c *self)
{
    C2ChainPF_028c *p = GT_LOAD_P(C2ChainPF_028c, self->ptr);
    p->value = value;
    return p;
}
