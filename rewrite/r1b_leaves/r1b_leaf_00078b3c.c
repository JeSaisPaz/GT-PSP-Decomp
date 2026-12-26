/* GT PSP EBOOT 0x00078b3c - set byte at block +0x3f8 */
#include "r1b_leaves.h"

R1bVecBlock3ec *r1b_scene_block_set_3f8_00078b3c(R1bSceneBlockRef *self, u32 value_word)
{
    u8 value = (u8) value_word;
    R1bVecBlock3ec *block = GT_LOAD_P(R1bVecBlock3ec, self->block);
    block->field_3f8 = value;
    return block;
}
