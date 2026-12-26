/* GT PSP EBOOT 0x002f7814 - r6_scene_g002f7814 */
#include "r6_scene.h"

typedef struct R6SceneF002f7814_self {
    GT_PTR32(const void) field_0;
} R6SceneF002f7814_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF002f7814_self, field_0) == 0, "r6scenef002f7814_self field_0");
_Static_assert(sizeof(R6SceneF002f7814_self) >= 4, "r6scenef002f7814_self size");
#endif

extern const u8 r6_scene_xv_004d3848[];
extern void r6_scene_ext_002f74e8(const void *a0);

void r6_scene_g002f7814(R6SceneF002f7814_self * self);

void r6_scene_g002f7814(R6SceneF002f7814_self * self)
{
    r6_scene_ext_002f74e8(self);
    GT_STORE_P(self->field_0 , r6_scene_xv_004d3848);
    return;
}
