/* GT PSP EBOOT 0x002faa94 - r6_scene_g002faa94 */
#include "r6_scene.h"

typedef struct R6SceneF002faa94_self {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
} R6SceneF002faa94_self;
_Static_assert(__builtin_offsetof(R6SceneF002faa94_self, field_0) == 0, "r6scenef002faa94_self field_0");
_Static_assert(__builtin_offsetof(R6SceneF002faa94_self, field_4) == 4, "r6scenef002faa94_self field_4");
_Static_assert(__builtin_offsetof(R6SceneF002faa94_self, field_8) == 8, "r6scenef002faa94_self field_8");
_Static_assert(__builtin_offsetof(R6SceneF002faa94_self, field_c) == 12, "r6scenef002faa94_self field_c");
_Static_assert(sizeof(R6SceneF002faa94_self) >= 16, "r6scenef002faa94_self size");
typedef struct R6SceneF002faa94_p_a1 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
} R6SceneF002faa94_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF002faa94_p_a1, field_0) == 0, "r6scenef002faa94_p_a1 field_0");
_Static_assert(__builtin_offsetof(R6SceneF002faa94_p_a1, field_4) == 4, "r6scenef002faa94_p_a1 field_4");
_Static_assert(__builtin_offsetof(R6SceneF002faa94_p_a1, field_8) == 8, "r6scenef002faa94_p_a1 field_8");
_Static_assert(__builtin_offsetof(R6SceneF002faa94_p_a1, field_c) == 12, "r6scenef002faa94_p_a1 field_c");
_Static_assert(sizeof(R6SceneF002faa94_p_a1) >= 16, "r6scenef002faa94_p_a1 size");

extern void r6_scene_ext_002faa88(const void *a0);

void r6_scene_g002faa94(R6SceneF002faa94_self * self, R6SceneF002faa94_p_a1 * p_a1);

void r6_scene_g002faa94(R6SceneF002faa94_self * self, R6SceneF002faa94_p_a1 * p_a1)
{
    u32 u_1;
    u32 u_2;
    u32 u_3;
    u_1 = p_a1->field_0;
    u_2 = p_a1->field_4;
    u_3 = p_a1->field_8;
    self->field_c = p_a1->field_c;
    self->field_0 = u_1;
    self->field_4 = u_2;
    self->field_8 = u_3;
    r6_scene_ext_002faa88(self);
    return;
}
