/* GT PSP EBOOT 0x0008d488 - ReplayTrack limit state */
#include "r1b_leaves.h"

s32 replay_track_limit_state_0008d488(R1bReplayTrack *self)
{
    return self->flag_6a == 1u ? 2 : -1;
}
