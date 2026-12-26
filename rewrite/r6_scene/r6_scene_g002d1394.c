/* GT PSP EBOOT 0x002d1394 - r6_scene_g002d1394 */
#include "r6_scene.h"

typedef struct R6SceneF002d1394_p_a0 {
    u8 pad_000[4];
    u32 field_4;
    u32 field_8;
    s8 field_c;
} R6SceneF002d1394_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002d1394_p_a0, field_4) == 4, "r6scenef002d1394_p_a0 field_4");
_Static_assert(__builtin_offsetof(R6SceneF002d1394_p_a0, field_8) == 8, "r6scenef002d1394_p_a0 field_8");
_Static_assert(__builtin_offsetof(R6SceneF002d1394_p_a0, field_c) == 12, "r6scenef002d1394_p_a0 field_c");
_Static_assert(sizeof(R6SceneF002d1394_p_a0) >= 13, "r6scenef002d1394_p_a0 size");

extern void r6_scene_ext_002d1358(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void r6_scene_ext_00331254(u32 a0);

void r6_scene_g002d1394(R6SceneF002d1394_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g002d1394(R6SceneF002d1394_p_a0 * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    r6_scene_ext_002d1358(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    if ((((u8) p_a0->field_c) != '\0')) {
        r6_scene_ext_00331254(p_a0->field_4);
        p_a0->field_c = 0;
        p_a0->field_8 = 0;
        p_a0->field_4 = 0;
    }
    return;
}
