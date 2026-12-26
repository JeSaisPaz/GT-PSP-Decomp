/* GT PSP EBOOT 0x003061cc - r6_scene_g003061cc */
#include "r6_scene.h"

typedef struct R6SceneF003061cc_p_a0 {
    u8 pad_000[44];
    u8 field_2c;
} R6SceneF003061cc_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF003061cc_p_a0, field_2c) == 44, "r6scenef003061cc_p_a0 field_2c");
_Static_assert(sizeof(R6SceneF003061cc_p_a0) >= 45, "r6scenef003061cc_p_a0 size");

extern u32 r6_scene_xdata_00543414;
extern void r6_scene_ext_0031b9b4(u32 a0, const void *a1);

void r6_scene_g003061cc(R6SceneF003061cc_p_a0 * p_a0);

void r6_scene_g003061cc(R6SceneF003061cc_p_a0 * p_a0)
{
    if ((p_a0 == 0)) {
        return;
    }
    r6_scene_ext_0031b9b4(gt_u32_from_ptr(&r6_scene_xdata_00543414), &p_a0->field_2c);
    return;
}
