/* GT PSP EBOOT 0x002f7cd8 - r6_scene_g002f7cd8 */
#include "r6_scene.h"

typedef struct R6SceneF002f7cd8_p_a0 {
    u8 pad_000[16];
    u8 field_10;
    u8 pad_011[63];
    u8 field_50;
} R6SceneF002f7cd8_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f7cd8_p_a0, field_10) == 16, "r6scenef002f7cd8_p_a0 field_10");
_Static_assert(__builtin_offsetof(R6SceneF002f7cd8_p_a0, field_50) == 80, "r6scenef002f7cd8_p_a0 field_50");
_Static_assert(sizeof(R6SceneF002f7cd8_p_a0) >= 81, "r6scenef002f7cd8_p_a0 size");

extern void r6_scene_ext_00352510(void);
extern void r6_scene_ext_003527f4(const void *a0);

void r6_scene_g002f7cd8(R6SceneF002f7cd8_p_a0 * p_a0);

void r6_scene_g002f7cd8(R6SceneF002f7cd8_p_a0 * p_a0)
{
    r6_scene_ext_003527f4(&p_a0->field_10);
    r6_scene_ext_00352510();
    p_a0->field_50 = 1;
    return;
}
