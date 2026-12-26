/* GT PSP EBOOT 0x002f3398 - r6_scene_g002f3398 */
#include "r6_scene.h"

typedef struct R6SceneF002f3398_self {
    u8 field_0;
    u8 field_1;
    u16 field_2;
    u32 field_4;
    u32 field_8;
} R6SceneF002f3398_self;
_Static_assert(__builtin_offsetof(R6SceneF002f3398_self, field_0) == 0, "r6scenef002f3398_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF002f3398_self, field_1) == 1, "r6scenef002f3398_self field_1");
_Static_assert(__builtin_offsetof(R6SceneF002f3398_self, field_2) == 2, "r6scenef002f3398_self field_2");
_Static_assert(__builtin_offsetof(R6SceneF002f3398_self, field_4) == 4, "r6scenef002f3398_self field_4");
_Static_assert(__builtin_offsetof(R6SceneF002f3398_self, field_8) == 8, "r6scenef002f3398_self field_8");
_Static_assert(sizeof(R6SceneF002f3398_self) >= 12, "r6scenef002f3398_self size");

extern s32 r6_scene_ext_0034e7b4(u32 a0, u32 a1, u32 a2);
extern u32 r6_scene_ext_0034e814(u32 a0, u32 a1, u32 a2);

void r6_scene_g002f3398(R6SceneF002f3398_self * self);

void r6_scene_g002f3398(R6SceneF002f3398_self * self)
{
    u32 u_1;
    s32 i_2;
    i_2 = 4;
    if ((-1 < (s8)self->field_0)) {
        if ((self->field_1 != 3)) {
            i_2 = 2;
        }
        if (((self->field_0 & 1) == 0)) {
            u_1 = r6_scene_ext_0034e814(0x88ebu, (i_2 * (u32)self->field_2), self->field_4);
            self->field_8 = u_1;
        } else {
            u_1 = r6_scene_ext_0034e7b4(0x88ebu, (i_2 * (u32)self->field_2), self->field_4);
            self->field_8 = u_1;
            self->field_0 = (self->field_0 | 128);
        }
    }
    return;
}
