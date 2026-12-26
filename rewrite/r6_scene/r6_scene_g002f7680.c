/* GT PSP EBOOT 0x002f7680 - r6_scene_g002f7680 */
#include "r6_scene.h"

typedef struct R6SceneF002f7680_self {
    GT_PTR32(const void) field_0;
    u8 pad_004[208];
    u32 field_d4;
} R6SceneF002f7680_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF002f7680_self, field_0) == 0, "r6scenef002f7680_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF002f7680_self, field_d4) == 212, "r6scenef002f7680_self field_d4");
_Static_assert(sizeof(R6SceneF002f7680_self) >= 216, "r6scenef002f7680_self size");
#endif

extern const u8 r6_scene_xv_004d38a0[];
extern void r6_scene_ext_002f74e8(const void *a0);

void r6_scene_g002f7680(R6SceneF002f7680_self * self);

void r6_scene_g002f7680(R6SceneF002f7680_self * self)
{
    r6_scene_ext_002f74e8(self);
    GT_STORE_P(self->field_0 , r6_scene_xv_004d38a0);
    self->field_d4 = 0;
    return;
}
