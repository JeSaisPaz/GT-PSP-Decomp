/* GT PSP EBOOT 0x00353860 - set light `slot` to a homogeneous position (w = 0: directional) */
#include "p2_vfpu_mat_b.h"

void vfpu_gu_light_position_00353860(GtVfpuGuState *state, s32 slot, const float *position)
{
    GtVfpuGuLight *light = &state->lights_19c[slot];
    const float *m = GT_LOAD_P(const float, state->view_matrix_fe0);
    float p[4];
    s32 row;

#if defined(__mips__)
    __asm__ volatile("sv.q C000.q, %0" : "=m"(p));
    (void)position;
#else
    __builtin_memcpy(p, position, 16);
#endif
    for (row = 0; row < 3; ++row) {
        light->position_00[row] = p[row];
        light->view_position_0c[row] = gt_vdot4(m[row], p[0], m[4 + row], p[1], m[8 + row], p[2], m[12 + row], p[3]);
    }
    light->positional_24 = p[3] != 0.0f;
    light->dirty_26[0] = 1;
    light->dirty_26[1] = 1;
    state->dirty_06c |= 0x400u;
}
