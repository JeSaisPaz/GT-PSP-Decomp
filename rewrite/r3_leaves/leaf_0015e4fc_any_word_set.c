/* GT PSP EBOOT 0x0015e4fc - whether word at +0 or word at +8 is non-zero. */
#include "r3_leaves.h"

u32 leaf_0015e4fc_any_word_set(const R3WordPair *self)
{
    return (self->first_00 != 0u || self->third_08 != 0u) ? 1u : 0u;
}
