/* GT PSP EBOOT 0x002cd1e4 - r6_scene_fn_2cd1e4 */
#include "r6_scene.h"

typedef struct R6SceneF002cd1e4_self {
    u32 field_0;
    u32 field_4;
    u32 field_8;
} R6SceneF002cd1e4_self;
_Static_assert(sizeof(R6SceneF002cd1e4_self) >= 12, "r6scenef002cd1e4_self size");
typedef struct R6SceneFrameF002cd1e4 {
    u32 l_30;
    u32 l_2c;
    u32 l_28;
} R6SceneFrameF002cd1e4;
_Static_assert(sizeof(R6SceneFrameF002cd1e4) >= 12, "r6sceneframef002cd1e4 size");

extern float r6_scene_fn_00346720(void *a0);
extern float r6_scene_fn_003469a0(void *a0, void *a1);
extern void r6_scene_fn_00346a68(void *a0, void *a1, void *a2);

float r6_scene_fn_2cd1e4(R6SceneF002cd1e4_self * self, void * p_a1, void * p_a2, void * p_a3);

float r6_scene_fn_2cd1e4(R6SceneF002cd1e4_self * self, void * p_a1, void * p_a2, void * p_a3)
{
    R6SceneFrameF002cd1e4 frame;
    float f_1;
    float f_2;
    float f_3;
    frame.l_2c = self->field_4;
    frame.l_28 = self->field_8;
    frame.l_30 = self->field_0;
    r6_scene_fn_00346a68(&frame.l_30, &frame.l_30, p_a2);
    f_1 = (float)r6_scene_fn_00346720(&frame.l_30);
    f_2 = (float)r6_scene_fn_003469a0(&frame.l_30, p_a1);
    f_3 = (float)r6_scene_fn_003469a0(&frame.l_30, p_a3);
    f_1 = (r6_scene_sqrtf(f_1) * 343.3f);
    if ((f_1 < f_2)) {
        f_2 = f_1;
    }
    if (f_1 < f_2)
        f_2 = f_1;
    {
        float denominator = f_1 - f_3;
        float result = 3.4028235e+38f;

        if (0.0f <= denominator)
            result = (f_1 - f_2) / denominator;
        return result;
    }
}
