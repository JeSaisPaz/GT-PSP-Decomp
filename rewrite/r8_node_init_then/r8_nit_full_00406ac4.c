/* GT PSP EBOOT 0x00406ac4 - initialises a 16-byte node and tail-calls 0x00406aa0 */
#include "r8_node_init_then.h"

u32 r8_nit_full_00406ac4(R8Node16 *self, u32 value, const R8Pair8 *pair)
{
    self->word0 = value;
    self->word1 = pair->first;
    self->word2 = pair->second;
    self->word3 = 0u;
    return r8_ext_00406aa0(self);
}
