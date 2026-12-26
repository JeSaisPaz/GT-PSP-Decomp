/* GT PSP EBOOT 0x002f77e4 - r6_scene_g002f77e4 */
#include "r6_scene.h"

typedef struct R6SceneF002f77e4_self {
    GT_PTR32(const void) field_0;
} R6SceneF002f77e4_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF002f77e4_self, field_0) == 0, "r6scenef002f77e4_self field_0");
_Static_assert(sizeof(R6SceneF002f77e4_self) >= 4, "r6scenef002f77e4_self size");
#endif

extern const u8 r6_scene_xv_004d3848[];
extern void r6_scene_ext_002f74e8(const void *a0);

void r6_scene_g002f77e4(R6SceneF002f77e4_self * self);

void r6_scene_g002f77e4(R6SceneF002f77e4_self * self)
{
    r6_scene_ext_002f74e8(self);
    GT_STORE_P(self->field_0 , r6_scene_xv_004d3848);
    return;
}
