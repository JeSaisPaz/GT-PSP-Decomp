/* GT PSP EBOOT 0x0042d44c - build a 0x20-byte holder storing the two words at +0x18/+0x1c and assign it;
 * the helper ignores $a1. Return self. */
#include "c2_chains.h"

C2Holder *c2_chain_call_return_self_0042d44c(C2Holder *self, u32 unused_argument, u32 first_word, u32 second_word)
{
    c2_holder_assign_pair_0029ec50(self, unused_argument, first_word, second_word);
    return self;
}
