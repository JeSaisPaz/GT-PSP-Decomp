/* GT PSP EBOOT 0x004004a0 - initialises a 16-byte node and tail-calls 0x00400484 */
#include "r8_node_init_then.h"

u32 r8_nit_full_004004a0(R8Node16 *self, u32 value, const R8Pair8 *pair)
{
    self->word0 = value;
    self->word1 = pair->first;
    self->word2 = pair->second;
    self->word3 = 0u;
    return r8_ext_00400484(self);
}
