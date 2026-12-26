/* GT PSP EBOOT 0x00309bf8 - r6_scene_g00309bf8 */
#include "r6_scene.h"

typedef struct R6SceneF00309bf8_self {
    GT_PTR32(const void) field_0;
    u8 pad_004[58];
    u8 field_3e;
    u8 pad_03f[185];
    u8 field_f8;
} R6SceneF00309bf8_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF00309bf8_self, field_0) == 0, "r6scenef00309bf8_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF00309bf8_self, field_3e) == 62, "r6scenef00309bf8_self field_3e");
_Static_assert(__builtin_offsetof(R6SceneF00309bf8_self, field_f8) == 248, "r6scenef00309bf8_self field_f8");
_Static_assert(sizeof(R6SceneF00309bf8_self) >= 249, "r6scenef00309bf8_self size");
#endif

extern const u8 r6_scene_xv_004d3c08[];
extern void r6_scene_ext_00308d6c(const void *a0);
extern void r6_scene_ext_00309bcc(const void *a0);
extern void r6_scene_ext_0030a008(const void *a0);

void r6_scene_g00309bf8(R6SceneF00309bf8_self * self);

void r6_scene_g00309bf8(R6SceneF00309bf8_self * self)
{
    r6_scene_ext_0030a008(self);
    GT_STORE_P(self->field_0 , r6_scene_xv_004d3c08);
    r6_scene_ext_00308d6c(&self->field_f8);
    r6_scene_ext_00309bcc(self);
    return;
}
