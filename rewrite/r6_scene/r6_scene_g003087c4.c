/* GT PSP EBOOT 0x003087c4 - r6_scene_g003087c4 */
#include "r6_scene.h"

typedef struct R6SceneF003087c4_self {
    GT_PTR32(const void) field_0;
    u8 pad_004[4];
    u8 field_8;
    u8 pad_009[23];
    u8 field_20;
} R6SceneF003087c4_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF003087c4_self, field_0) == 0, "r6scenef003087c4_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF003087c4_self, field_8) == 8, "r6scenef003087c4_self field_8");
_Static_assert(__builtin_offsetof(R6SceneF003087c4_self, field_20) == 32, "r6scenef003087c4_self field_20");
_Static_assert(sizeof(R6SceneF003087c4_self) >= 33, "r6scenef003087c4_self size");
#endif

extern const u8 r6_scene_xv_004d3b80[];
extern void r6_scene_ext_003081d8(const void *a0);
extern u32 r6_scene_ext_00308778(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern void r6_scene_ext_00309df0(const void *a0);
extern void r6_scene_ext_00360654(const void *a0);

void r6_scene_g003087c4(R6SceneF003087c4_self * self, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

void r6_scene_g003087c4(R6SceneF003087c4_self * self, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    GT_STORE_P(self->field_0 , r6_scene_xv_004d3b80);
    r6_scene_ext_00308778(self, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    r6_scene_ext_00309df0(&self->field_20);
    r6_scene_ext_003081d8(self);
    r6_scene_ext_00360654(self);
    return;
}
