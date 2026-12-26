/* GT PSP EBOOT 0x002edde0 - forward the state, argument and masked state field to 0x2edc40. */
#include "r6_scene.h"

void r6_scene_tail_002edc40(R6SceneStateHolder *self, u32 a, u32 mask)
{
    R6SceneMaskState *state = GT_LOAD_P(R6SceneMaskState, self->state);
    r6_scene_fn_002edc40(state, a, state->field_2a0 & mask);
}
