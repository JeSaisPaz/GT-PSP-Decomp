/* GT PSP EBOOT 0x0001e14c - core_construct_from_word_0001e14c. */
#include "r1_core.h"

GtObjectPrefix *core_construct_from_word_0001e14c(GtObjectPrefix *self)
{
    u32 source = core_slot_004deb1c;
    core_base_0024f224(self, &source);
    return self;
}
