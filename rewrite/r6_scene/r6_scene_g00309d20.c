/* GT PSP EBOOT 0x00309d20 - r6_scene_g00309d20 */
#include "r6_scene.h"

typedef struct R6SceneF00309d20_p_a0 {
    u8 pad_000[248];
    u8 field_f8;
} R6SceneF00309d20_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF00309d20_p_a0, field_f8) == 248, "r6scenef00309d20_p_a0 field_f8");
_Static_assert(sizeof(R6SceneF00309d20_p_a0) >= 249, "r6scenef00309d20_p_a0 size");

extern void r6_scene_ext_00308304(const void *a0);
extern void r6_scene_ext_00309bcc(const void *a0);
extern void r6_scene_ext_00309f38(const void *a0);

void r6_scene_g00309d20(R6SceneF00309d20_p_a0 * p_a0);

void r6_scene_g00309d20(R6SceneF00309d20_p_a0 * p_a0)
{
    r6_scene_ext_00309f38(p_a0);
    r6_scene_ext_00308304(&p_a0->field_f8);
    r6_scene_ext_00309bcc(p_a0);
    return;
}
