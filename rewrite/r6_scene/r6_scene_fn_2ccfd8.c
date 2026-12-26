/* GT PSP EBOOT 0x002ccfd8 - r6_scene_fn_2ccfd8 */
#include "r6_scene.h"

typedef struct R6SceneF002ccfd8_self {
    float field_0;
    float field_4;
    float field_8;
} R6SceneF002ccfd8_self;
_Static_assert(sizeof(R6SceneF002ccfd8_self) >= 12, "r6scenef002ccfd8_self size");
typedef struct R6SceneF002ccfd8_p_a1 {
    s8 field_0;
    s8 field_1;
    s8 field_2;
} R6SceneF002ccfd8_p_a1;
_Static_assert(sizeof(R6SceneF002ccfd8_p_a1) >= 3, "r6scenef002ccfd8_p_a1 size");

extern void r6_scene_fn_003465e8(void *a0, float a1);
extern float r6_scene_fn_00346720(void *a0);

void r6_scene_fn_2ccfd8(R6SceneF002ccfd8_self * self, R6SceneF002ccfd8_p_a1 * p_a1);

void r6_scene_fn_2ccfd8(R6SceneF002ccfd8_self * self, R6SceneF002ccfd8_p_a1 * p_a1)
{
    s8 c_1;
    s8 c_2;
    float f_3;
    c_1 = p_a1->field_1;
    c_2 = p_a1->field_2;
    self->field_0 = (float)(s32)p_a1->field_0;
    self->field_4 = (float)(s32)c_1;
    self->field_8 = (float)(s32)c_2;
    f_3 = (float)r6_scene_fn_00346720(self);
    r6_scene_fn_003465e8(self, (1.0f / r6_scene_sqrtf(f_3)));
    return;
}
