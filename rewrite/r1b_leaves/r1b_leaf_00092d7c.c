/* GT PSP EBOOT 0x00092d7c - initialize handle tail sentinel */
#include "r1b_leaves.h"

u32 r1b_handle_tail_init_00092d7c(R1bHandleTail4 *self)
{
    self->tag = 0xff;
    self->pad_01[2] = 0;
    self->pad_01[0] = 0;
    self->pad_01[1] = 0;
    return 0xffffffffu;
}
