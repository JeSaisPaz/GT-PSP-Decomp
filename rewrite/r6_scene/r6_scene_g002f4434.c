/* GT PSP EBOOT 0x002f4434 - r6_scene_g002f4434 */
#include "r6_scene.h"

typedef struct R6SceneF002f4434_p_a0 {
    u8 pad_000[12];
    s16 field_c;
    u8 pad_00e[134];
    s32 field_94;
} R6SceneF002f4434_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f4434_p_a0, field_c) == 12, "r6scenef002f4434_p_a0 field_c");
_Static_assert(__builtin_offsetof(R6SceneF002f4434_p_a0, field_94) == 148, "r6scenef002f4434_p_a0 field_94");
_Static_assert(sizeof(R6SceneF002f4434_p_a0) >= 152, "r6scenef002f4434_p_a0 size");

extern u32 r6_scene_xdata_005431b8;
extern void r6_scene_ext_0034f7dc(void);

void r6_scene_g002f4434(R6SceneF002f4434_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002f4434(R6SceneF002f4434_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    (void)p_a1;
    (void)p_a2;
    (void)p_a3;
    (void)p_t0;
    (void)p_t1;
    (void)p_t2;
    (void)p_t3;
    (void)p_f12;
    (void)p_f13;
    (void)p_f14;
    (void)p_f15;
    (void)p_f16;
    (void)p_f17;
    (void)p_f18;
    (void)p_f19;
    if ((r6_scene_xdata_005431b8 == 0)) {
        return;
    }
    r6_scene_xdata_005431b8 = 0;
    if (((p_a0->field_c != 0) && (p_a0->field_94 != 0))) {
        r6_scene_ext_0034f7dc();
    }
    return;
}
