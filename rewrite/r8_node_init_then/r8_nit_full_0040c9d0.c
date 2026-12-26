/* GT PSP EBOOT 0x0040c9d0 - initialises a 16-byte node and tail-calls 0x0040c9b4 */
#include "r8_node_init_then.h"

u32 r8_nit_full_0040c9d0(R8Node16 *self, u32 value, const R8Pair8 *pair)
{
    self->word0 = value;
    self->word1 = pair->first;
    self->word2 = pair->second;
    self->word3 = 0u;
    return r8_ext_0040c9b4(self);
}
