/* GT PSP EBOOT 0x00308290 - r6_scene_g00308290 */
#include "r6_scene.h"

typedef struct R6SceneF00308290_p_a0 {
    u8 pad_000[40];
    s32 field_28;
    u8 pad_02c[4];
    s8 field_30;
} R6SceneF00308290_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF00308290_p_a0, field_28) == 40, "r6scenef00308290_p_a0 field_28");
_Static_assert(__builtin_offsetof(R6SceneF00308290_p_a0, field_30) == 48, "r6scenef00308290_p_a0 field_30");
_Static_assert(sizeof(R6SceneF00308290_p_a0) >= 49, "r6scenef00308290_p_a0 size");

extern u32 r6_scene_xdata_00543454;
extern void r6_scene_ext_00330d40(u32 a0);
extern void r6_scene_ext_00330d80(u32 a0);
extern void r6_scene_ext_00331254(u32 a0);

void r6_scene_g00308290(R6SceneF00308290_p_a0 * p_a0);

void r6_scene_g00308290(R6SceneF00308290_p_a0 * p_a0)
{
    s32 i_1;
    r6_scene_ext_00330d40(gt_u32_from_ptr(&r6_scene_xdata_00543454));
    i_1 = 0;
    if ((p_a0->field_30 != '\0')) {
        i_1 = p_a0->field_28;
        p_a0->field_30 = 0;
        p_a0->field_28 = 0;
    }
    r6_scene_ext_00330d80(gt_u32_from_ptr(&r6_scene_xdata_00543454));
    if ((i_1 == 0)) {
        return;
    }
    r6_scene_ext_00331254((u32) i_1);
    return;
}
