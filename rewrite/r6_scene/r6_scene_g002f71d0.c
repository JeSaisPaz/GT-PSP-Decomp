/* GT PSP EBOOT 0x002f71d0 - r6_scene_g002f71d0 */
#include "r6_scene.h"

typedef struct R6SceneF002f71d0_self {
    GT_PTR32(const void) field_0;
} R6SceneF002f71d0_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF002f71d0_self, field_0) == 0, "r6scenef002f71d0_self field_0");
_Static_assert(sizeof(R6SceneF002f71d0_self) >= 4, "r6scenef002f71d0_self size");
#endif

extern const u8 r6_scene_xv_004d38a0[];
extern void r6_scene_ext_002f6c7c(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);
extern u32 r6_scene_ext_002f712c(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

u32 r6_scene_g002f71d0(R6SceneF002f71d0_self * self, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

u32 r6_scene_g002f71d0(R6SceneF002f71d0_self * self, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    GT_STORE_P(self->field_0 , r6_scene_xv_004d38a0);
    r6_scene_ext_002f6c7c(self, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return r6_scene_ext_002f712c(self, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
}
