/* GT PSP EBOOT 0x0030580c - pointer member at +0x0 plus +256. */
#include "c2_chained.h"

u8 *c2_chain_ptr_member_address_0030580c(C2ChainOVoid_0000 *self)
{
    return (u8 *)GT_LOAD_P(void, self->ptr) + 256;
}
