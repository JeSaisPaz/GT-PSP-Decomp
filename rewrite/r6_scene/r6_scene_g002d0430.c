/* GT PSP EBOOT 0x002d0430 - r6_scene_g002d0430 */
#include "r6_scene.h"

typedef struct R6SceneF002d0430_self {
    GT_PTR32(const void) field_0;
} R6SceneF002d0430_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF002d0430_self, field_0) == 0, "r6scenef002d0430_self field_0");
_Static_assert(sizeof(R6SceneF002d0430_self) >= 4, "r6scenef002d0430_self size");
#endif

extern u32 r6_scene_xdata_0053c4dc;
extern const u8 r6_scene_xv_004d2e20[];
extern u32 r6_scene_ext_002cbfc4(const void *a0);

u32 r6_scene_g002d0430(R6SceneF002d0430_self * self);

u32 r6_scene_g002d0430(R6SceneF002d0430_self * self)
{
    GT_STORE_P(self->field_0 , r6_scene_xv_004d2e20);
    r6_scene_xdata_0053c4dc = 0;
    return r6_scene_ext_002cbfc4(self);
}
