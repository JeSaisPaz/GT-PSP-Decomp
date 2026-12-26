/* GT PSP EBOOT 0x002f5744 - r6_scene_g002f5744 */
#include "r6_scene.h"

typedef struct R6SceneF002f5744_p_a0 {
    u8 pad_000[20];
    u8 field_14;
    u8 pad_015[3];
    u8 field_18;
} R6SceneF002f5744_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f5744_p_a0, field_14) == 20, "r6scenef002f5744_p_a0 field_14");
_Static_assert(__builtin_offsetof(R6SceneF002f5744_p_a0, field_18) == 24, "r6scenef002f5744_p_a0 field_18");
_Static_assert(sizeof(R6SceneF002f5744_p_a0) >= 25, "r6scenef002f5744_p_a0 size");

extern void r6_scene_ext_0043d76c(const void *a0, const void *a1);
extern void r6_scene_ext_0043d83c(const void *a0, const void *a1);

void r6_scene_g002f5744(R6SceneF002f5744_p_a0 * p_a0, void * p_a1);

void r6_scene_g002f5744(R6SceneF002f5744_p_a0 * p_a0, void * p_a1)
{
    r6_scene_ext_0043d83c(p_a1, &p_a0->field_14);
    r6_scene_ext_0043d76c(p_a1, &p_a0->field_18);
    return;
}
