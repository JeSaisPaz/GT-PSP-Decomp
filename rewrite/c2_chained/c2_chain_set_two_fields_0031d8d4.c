/* GT PSP EBOOT 0x0031d8d4 - store first arg at +0x0 and second at +0x4. */
#include "c2_chained.h"

void c2_chain_set_two_fields_0031d8d4(C2Chain2_0004_0000 *self, u32 first, u32 second)
{
    self->f_0000 = first;
    self->f_0004 = second;
}
