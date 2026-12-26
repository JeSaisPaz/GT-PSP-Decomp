/* GT PSP EBOOT 0x00308358 - r6_scene_g00308358 */
#include "r6_scene.h"

typedef struct R6SceneF00308358_p_a0 {
    u8 pad_000[8];
    s32 field_8;
} R6SceneF00308358_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF00308358_p_a0, field_8) == 8, "r6scenef00308358_p_a0 field_8");
_Static_assert(sizeof(R6SceneF00308358_p_a0) >= 12, "r6scenef00308358_p_a0 size");

extern void r6_scene_ext_0030aa58(s32 a0);

void r6_scene_g00308358(R6SceneF00308358_p_a0 *p_a0);

void r6_scene_g00308358(R6SceneF00308358_p_a0 *p_a0)
{
    s32 owned = p_a0->field_8;

    p_a0->field_8 = 0;
    if (owned != 0)
        r6_scene_ext_0030aa58(owned);
}
