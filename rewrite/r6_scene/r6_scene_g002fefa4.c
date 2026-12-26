/* GT PSP EBOOT 0x002fefa4 - r6_scene_g002fefa4 */
#include "r6_scene.h"

typedef struct R6SceneF002fefa4_p_a0 {
    u8 pad_000[124];
    s32 field_7c;
} R6SceneF002fefa4_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002fefa4_p_a0, field_7c) == 124, "r6scenef002fefa4_p_a0 field_7c");
_Static_assert(sizeof(R6SceneF002fefa4_p_a0) >= 128, "r6scenef002fefa4_p_a0 size");
typedef struct R6SceneF002fefa4_p_a1 {
    u8 pad_000[234];
    s16 field_ea;
} R6SceneF002fefa4_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF002fefa4_p_a1, field_ea) == 234, "r6scenef002fefa4_p_a1 field_ea");
_Static_assert(sizeof(R6SceneF002fefa4_p_a1) >= 236, "r6scenef002fefa4_p_a1 size");
typedef struct R6SceneF002fefa4_p_a2 {
    u8 pad_000[234];
    s16 field_ea;
} R6SceneF002fefa4_p_a2;
_Static_assert(__builtin_offsetof(R6SceneF002fefa4_p_a2, field_ea) == 234, "r6scenef002fefa4_p_a2 field_ea");
_Static_assert(sizeof(R6SceneF002fefa4_p_a2) >= 236, "r6scenef002fefa4_p_a2 size");

extern s32 r6_scene_ext_002fef64(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

void *r6_scene_g002fefa4(R6SceneF002fefa4_p_a0 * p_a0, R6SceneF002fefa4_p_a1 * p_a1, R6SceneF002fefa4_p_a2 * p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3);

void *r6_scene_g002fefa4(R6SceneF002fefa4_p_a0 * p_a0, R6SceneF002fefa4_p_a1 * p_a1, R6SceneF002fefa4_p_a2 * p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3)
{
    (void)p_a3;
    return gt_ptr_from_u32(r6_scene_ext_002fef64(p_a0, (p_a0->field_7c + ((p_a1->field_ea << 0x3u) - (p_a1->field_ea << 0x1u))), (p_a0->field_7c + ((p_a2->field_ea << 0x3u) - (p_a2->field_ea << 0x1u))), p_a0->field_7c, p_t0, p_t1, p_t2, p_t3));
}
