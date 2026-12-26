/* GT PSP EBOOT 0x003538e8 - set the direction of light `slot` */
#include "p2_vfpu_mat_b.h"

void vfpu_gu_light_direction_003538e8(GtVfpuGuState *state, s32 slot, const float *direction)
{
    GtVfpuGuLight *light = &state->lights_19c[slot];
    const float *m = GT_LOAD_P(const float, state->view_matrix_fe0);
    float d[4];
    s32 row;

#if defined(__mips__)
    __asm__ volatile("sv.q C000.q, %0" : "=m"(d));
    (void)direction;
#else
    __builtin_memcpy(d, direction, 12);
#endif
    for (row = 0; row < 3; ++row)
        light->view_direction_18[row] = gt_vdot4(m[row], d[0], m[4 + row], d[1], m[8 + row], d[2], 0.0f, 0.0f);
    light->dirty_26[0] = 1;
    light->dirty_26[1] = 1;
    state->dirty_06c |= 0x400u;
}
