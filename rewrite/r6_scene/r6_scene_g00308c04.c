/* GT PSP EBOOT 0x00308c04 - r6_scene_g00308c04 */
#include "r6_scene.h"

typedef struct R6SceneF00308c04_self {
    GT_PTR32(const void) field_0;
    u8 pad_004[4];
    u8 field_8;
    u8 pad_009[23];
    u8 field_20;
} R6SceneF00308c04_self;
#if GT_GUEST_LAYOUT
_Static_assert(__builtin_offsetof(R6SceneF00308c04_self, field_0) == 0, "r6scenef00308c04_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF00308c04_self, field_8) == 8, "r6scenef00308c04_self field_8");
_Static_assert(__builtin_offsetof(R6SceneF00308c04_self, field_20) == 32, "r6scenef00308c04_self field_20");
_Static_assert(sizeof(R6SceneF00308c04_self) >= 33, "r6scenef00308c04_self size");
#endif

extern const u8 r6_scene_xv_004d3b80[];
extern void r6_scene_ext_00308bcc(const void *a0);
extern void r6_scene_ext_0030a0cc(const void *a0);

void r6_scene_g00308c04(R6SceneF00308c04_self * self);

void r6_scene_g00308c04(R6SceneF00308c04_self * self)
{
    r6_scene_ext_00308bcc(self);
    GT_STORE_P(self->field_0 , r6_scene_xv_004d3b80);
    r6_scene_ext_0030a0cc(&self->field_20);
    return;
}
