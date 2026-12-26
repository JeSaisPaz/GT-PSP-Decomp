/* GT PSP EBOOT 0x002f3618 - r6_scene_g002f3618 */
#include "r6_scene.h"

typedef struct R6SceneF002f3618_self {
    u8 field_0;
    u8 pad_001[3];
    u8 field_4;
} R6SceneF002f3618_self;
_Static_assert(__builtin_offsetof(R6SceneF002f3618_self, field_0) == 0, "r6scenef002f3618_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF002f3618_self, field_4) == 4, "r6scenef002f3618_self field_4");
_Static_assert(sizeof(R6SceneF002f3618_self) >= 5, "r6scenef002f3618_self size");
typedef struct R6SceneF002f3618_p_a1 {
    s32 field_0;
    s32 field_4;
    u8 pad_008[4];
    s32 field_c;
} R6SceneF002f3618_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF002f3618_p_a1, field_0) == 0, "r6scenef002f3618_p_a1 field_0");
_Static_assert(__builtin_offsetof(R6SceneF002f3618_p_a1, field_4) == 4, "r6scenef002f3618_p_a1 field_4");
_Static_assert(__builtin_offsetof(R6SceneF002f3618_p_a1, field_c) == 12, "r6scenef002f3618_p_a1 field_c");
_Static_assert(sizeof(R6SceneF002f3618_p_a1) >= 16, "r6scenef002f3618_p_a1 size");

extern void r6_scene_ext_0043c45c(const void *a0, const void *a1);

void r6_scene_g002f3618(R6SceneF002f3618_self * self, R6SceneF002f3618_p_a1 * p_a1);

void r6_scene_g002f3618(R6SceneF002f3618_self * self, R6SceneF002f3618_p_a1 * p_a1)
{
    s32 i_1;
    r6_scene_ext_0043c45c(p_a1, &self->field_4);
    if ((p_a1->field_c == 0)) {
        if ((p_a1->field_4 == 0)) {
            return;
        }
        i_1 = p_a1->field_0;
    } else {
        i_1 = p_a1->field_0;
    }
    if ((i_1 != p_a1->field_4)) {
        self->field_0 = (self->field_0 & 254);
    }
    return;
}
