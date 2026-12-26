/* GT PSP EBOOT 0x0008d568 - ReplayBuffer flag +0xa0 */
#include "r1b_leaves.h"

u32 replay_buffer_flag_a0_0008d568(R1bReplayBufferHandle *self)
{
    return GT_LOAD_P(R1bReplayBuffer, self->buffer)->flag_a0;
}
