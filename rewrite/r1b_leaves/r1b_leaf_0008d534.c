/* GT PSP EBOOT 0x0008d534 - ReplayBuffer set flag +0x11 */
#include "r1b_leaves.h"

u32 replay_buffer_set_flag_11_0008d534(R1bReplayBufferHandle *self)
{
    GT_LOAD_P(R1bReplayBuffer, self->buffer)->flag_11 = 1;
    return 1u;
}
