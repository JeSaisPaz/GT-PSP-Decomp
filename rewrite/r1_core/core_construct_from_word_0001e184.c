/* GT PSP EBOOT 0x0001e184 - core_construct_from_word_0001e184. */
#include "r1_core.h"

GtObjectPrefix *core_construct_from_word_0001e184(GtObjectPrefix *self)
{
    u32 source = core_slot_004deb18;
    core_base_0024f224(self, &source);
    return self;
}
