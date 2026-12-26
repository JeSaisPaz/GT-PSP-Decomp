/* GT PSP EBOOT 0x000653c4 - set byte flag at +0x1c4 */
#include "r1b_leaves.h"

void r1b_object_set_flag1c4_000653c4(R1bObject1c4 *self, u32 value_word)
{
    u8 value = (u8) value_word;
    self->flag = value;
}
