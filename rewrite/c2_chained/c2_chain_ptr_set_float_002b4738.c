/* GT PSP EBOOT 0x002b4738 - store float through pointer member at +0x0 plus +0x258, return pointer.
 * The float argument is the first parameter in the source/decomp order; psp-gcc passes it in $f12,
 * the object pointer in $a0 (independent register files). */
#include "c2_chained.h"

C2ChainPF_0258 *c2_chain_ptr_set_float_002b4738(float value, C2ChainO_0000_PF_0258 *self)
{
    C2ChainPF_0258 *p = GT_LOAD_P(C2ChainPF_0258, self->ptr);
    p->value = value;
    return p;
}
