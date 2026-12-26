/* GT PSP EBOOT 0x00006a94 - clear the spectator flag and four state words. */
#include "r1_render.h"

void mspectatordisplayfac_callee_6a94(GtSpectatorState *state)
{
    state->flag_08 = 0u;
    state->slots[0] = 0u;
    state->slots[1] = 0u;
    state->slots[2] = 0u;
    state->slots[3] = 0u;
}
