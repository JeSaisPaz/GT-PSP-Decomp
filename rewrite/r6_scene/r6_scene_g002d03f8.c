/* GT PSP EBOOT 0x002d03f8 - r6_scene_g002d03f8 */
#include "r6_scene.h"

typedef struct R6SceneF002d03f8_self {
    GT_PTR32(const void) field_0;
} R6SceneF002d03f8_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF002d03f8_self, field_0) == 0, "r6scenef002d03f8_self field_0");
_Static_assert(sizeof(R6SceneF002d03f8_self) >= 4, "r6scenef002d03f8_self size");
#endif

extern GT_PTR32(const void) r6_scene_xdata_0053c4dc;
extern const u8 r6_scene_xv_004d2e20[];
extern void r6_scene_ext_002cc23c(const void *a0);

void r6_scene_g002d03f8(R6SceneF002d03f8_self * self);

void r6_scene_g002d03f8(R6SceneF002d03f8_self * self)
{
    r6_scene_ext_002cc23c(self);
    GT_STORE_P(self->field_0 , r6_scene_xv_004d2e20);
    GT_STORE_P(r6_scene_xdata_0053c4dc, self);
    return;
}
