/* GT PSP EBOOT 0x002f74e8 - r6_scene_g002f74e8 */
#include "r6_scene.h"

typedef struct R6SceneF002f74e8_self {
    GT_PTR32(const void) field_0;
    u8 pad_004[7];
    u8 field_b;
    u8 pad_00c[32];
    u8 field_2c;
} R6SceneF002f74e8_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF002f74e8_self, field_0) == 0, "r6scenef002f74e8_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF002f74e8_self, field_b) == 11, "r6scenef002f74e8_self field_b");
_Static_assert(__builtin_offsetof(R6SceneF002f74e8_self, field_2c) == 44, "r6scenef002f74e8_self field_2c");
_Static_assert(sizeof(R6SceneF002f74e8_self) >= 45, "r6scenef002f74e8_self size");
#endif

extern const u8 r6_scene_xv_004d37f0[];
extern void r6_scene_ext_002f7360(const void *a0);
extern void r6_scene_ext_0034eb48(const void *a0);

void r6_scene_g002f74e8(R6SceneF002f74e8_self * self);

void r6_scene_g002f74e8(R6SceneF002f74e8_self * self)
{
    r6_scene_ext_002f7360(self);
    GT_STORE_P(self->field_0 , r6_scene_xv_004d37f0);
    r6_scene_ext_0034eb48(&self->field_2c);
    return;
}
