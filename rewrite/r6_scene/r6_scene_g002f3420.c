/* GT PSP EBOOT 0x002f3420 - r6_scene_g002f3420 */
#include "r6_scene.h"

typedef struct R6SceneF002f3420_self {
    u8 field_0;
    u8 pad_001[7];
    u32 field_8;
} R6SceneF002f3420_self;
_Static_assert(__builtin_offsetof(R6SceneF002f3420_self, field_0) == 0, "r6scenef002f3420_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF002f3420_self, field_8) == 8, "r6scenef002f3420_self field_8");
_Static_assert(sizeof(R6SceneF002f3420_self) >= 12, "r6scenef002f3420_self size");

extern void r6_scene_ext_00355adc(u32 a0);

void r6_scene_g002f3420(R6SceneF002f3420_self * self);

void r6_scene_g002f3420(R6SceneF002f3420_self * self)
{
    u8 b_1;
    b_1 = self->field_0;
    if (((s8)b_1 < '\0')) {
        r6_scene_ext_00355adc(self->field_8);
        b_1 = self->field_0;
    }
    self->field_0 = (b_1 & 127);
    return;
}
