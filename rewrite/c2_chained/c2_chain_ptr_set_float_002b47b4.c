/* GT PSP EBOOT 0x002b47b4 - store float through pointer member at +0x0 plus +0x264, return pointer. */
#include "c2_chained.h"

C2ChainPF_0264 *c2_chain_ptr_set_float_002b47b4(float value, C2ChainO_0000_PF_0264 *self)
{
    C2ChainPF_0264 *p = GT_LOAD_P(C2ChainPF_0264, self->ptr);
    p->value = value;
    return p;
}
