/* GT PSP EBOOT 0x002f0a34 - r6_scene_g002f0a34 */
#include "r6_scene.h"

typedef struct R6SceneF002f0a34_self {
    float field_0;
    u8 pad_004[28];
    float field_20;
} R6SceneF002f0a34_self;
_Static_assert(__builtin_offsetof(R6SceneF002f0a34_self, field_0) == 0, "r6scenef002f0a34_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF002f0a34_self, field_20) == 32, "r6scenef002f0a34_self field_20");
_Static_assert(sizeof(R6SceneF002f0a34_self) >= 36, "r6scenef002f0a34_self size");

extern float r6_scene_ext_002f09b4(const void *a0);

float r6_scene_g002f0a34(R6SceneF002f0a34_self * self);

float r6_scene_g002f0a34(R6SceneF002f0a34_self * self)
{
    float f_1;
    float f_2;
    f_2 = self->field_20;
    f_1 = (float)r6_scene_ext_002f09b4(self);
    return (((f_2 + 1.0f) * f_1) / self->field_0);
}
