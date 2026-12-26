/* GT PSP EBOOT 0x002f6aac - r6_scene_g002f6aac */
#include "r6_scene.h"

typedef struct R6SceneF002f6aac_p_a0 {
    u8 pad_000[4];
    u32 field_4;
    u32 field_8;
    u8 pad_00c[32];
    u8 field_2c;
} R6SceneF002f6aac_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f6aac_p_a0, field_4) == 4, "r6scenef002f6aac_p_a0 field_4");
_Static_assert(__builtin_offsetof(R6SceneF002f6aac_p_a0, field_8) == 8, "r6scenef002f6aac_p_a0 field_8");
_Static_assert(__builtin_offsetof(R6SceneF002f6aac_p_a0, field_2c) == 44, "r6scenef002f6aac_p_a0 field_2c");
_Static_assert(sizeof(R6SceneF002f6aac_p_a0) >= 45, "r6scenef002f6aac_p_a0 size");

extern void r6_scene_ext_0034ecdc(const void *a0, u32 a1, u32 a2);
extern s32 r6_scene_ext_0034ed50(void);

u32 r6_scene_g002f6aac(R6SceneF002f6aac_p_a0 * p_a0, u8 p_a1, u32 p_a2, u32 p_a3);

u32 r6_scene_g002f6aac(R6SceneF002f6aac_p_a0 * p_a0, u8 p_a1, u32 p_a2, u32 p_a3)
{
    (void)p_a1;
    (void)p_a2;
    (void)p_a3;
    s32 i_1;
    r6_scene_ext_0034ecdc(&p_a0->field_2c, p_a0->field_4, p_a0->field_8);
    i_1 = r6_scene_ext_0034ed50();
    return (u8) ((i_1 != 0));
}
