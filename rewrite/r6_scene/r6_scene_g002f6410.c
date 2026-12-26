/* GT PSP EBOOT 0x002f6410 - r6_scene_g002f6410 */
#include "r6_scene.h"

typedef struct R6SceneF002f6410_p_a0 {
    u8 pad_000[44];
    u8 field_2c;
} R6SceneF002f6410_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f6410_p_a0, field_2c) == 44, "r6scenef002f6410_p_a0 field_2c");
_Static_assert(sizeof(R6SceneF002f6410_p_a0) >= 45, "r6scenef002f6410_p_a0 size");

extern void r6_scene_ext_002f63f0(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4);
extern void r6_scene_ext_0034e93c(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4);

void r6_scene_g002f6410(R6SceneF002f6410_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0);

void r6_scene_g002f6410(R6SceneF002f6410_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0)
{
    r6_scene_ext_002f63f0(p_a0, p_a1, p_a2, p_a3, p_t0);
    r6_scene_ext_0034e93c(&p_a0->field_2c, p_a1, p_a2, p_a3, p_t0);
    return;
}
