/* GT PSP EBOOT 0x0030a89c - r6_scene_g0030a89c */
#include "r6_scene.h"

typedef struct R6SceneF0030a89c_self {
    GT_PTR32(const void) field_0;
    u8 pad_004[58];
    u8 field_3e;
    u8 pad_03f[185];
    u8 field_f8;
    u8 pad_0f9[11];
    u32 field_104;
    u32 field_108;
} R6SceneF0030a89c_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF0030a89c_self, field_0) == 0, "r6scenef0030a89c_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF0030a89c_self, field_3e) == 62, "r6scenef0030a89c_self field_3e");
_Static_assert(__builtin_offsetof(R6SceneF0030a89c_self, field_f8) == 248, "r6scenef0030a89c_self field_f8");
_Static_assert(__builtin_offsetof(R6SceneF0030a89c_self, field_104) == 260, "r6scenef0030a89c_self field_104");
_Static_assert(__builtin_offsetof(R6SceneF0030a89c_self, field_108) == 264, "r6scenef0030a89c_self field_108");
_Static_assert(sizeof(R6SceneF0030a89c_self) >= 268, "r6scenef0030a89c_self size");
#endif

extern const u8 r6_scene_xv_004d3c68[];
extern void r6_scene_ext_0030a008(const void *a0);
extern void r6_scene_ext_0044882c(const void *a0);

void r6_scene_g0030a89c(R6SceneF0030a89c_self * self);

void r6_scene_g0030a89c(R6SceneF0030a89c_self * self)
{
    r6_scene_ext_0030a008(self);
    GT_STORE_P(self->field_0 , r6_scene_xv_004d3c68);
    r6_scene_ext_0044882c(&self->field_f8);
    self->field_108 = 0;
    self->field_104 = 0;
    return;
}
